#include "user_intercom.h"
#include <pthread.h>
#include "uart_ctrl.h"
#include "lv_msg_event.h"
#include "user_standby.h"
#include "user_gpio.h"
#include "layout_define.h"
#include "ringplay.h"
#include "tuya/tuya_api.h"
#include "user_common.h"
#define DELAY_LEN 100
#define Interphone_delay() OWNID == 1 ? usleep(DELAY_LEN * 3 * 1000) : usleep(DELAY_LEN *(OWNID - 2) * 1000)

typedef bool (*_InterPhoneReceiveEventHanle)(unsigned int send_id);

typedef struct
{
	unsigned short tm_year;
	unsigned char tm_mday;	// 1 ~ 31
	unsigned char tm_mon;	// 1 ~ 12
	unsigned char tm_wday;	// 0 ~ 6
	unsigned char tm_hour;	// 0 ~ 23
	unsigned char tm_min;	// 0 ~ 59
	unsigned char tm_sec;	// 0 ~ 59
	unsigned short tm_msec; // 0 ~ 999
} USER_INTERCOM_TM;

typedef struct
{
	char str[30];
	unsigned char cmd;
	_InterPhoneReceiveEventHanle handler;
} intercom_param_info;
static bool intercom_event_cmd_process(unsigned int send_id, unsigned int cmd);
/*****  串口读写句柄 *****/
static int intercom_uart_fd = -1;

//hlf:直供电门口机电源状态
static bool door1_power = false;
static bool door2_power = false;

bool door1_power_get()
{
	return door1_power;
}

void door1_power_set(bool state)
{
	door1_power = state;
}

bool door2_power_get()
{
	return door2_power;
}

void door2_power_set(bool state)
{
	door2_power = state;
}

// 开启摄像头
static int door1_open_reach_count = 0;
static void monitor_door1_open_reach_task(lv_task_t *task)
{
	uint8_t count = 0;//发两次双脉冲
	while(1)
	{
		++door1_open_reach_count;
		if (door1_open_reach_count == 1)
		{
			lock_state_ctrl(MON_CH_DOOR1, true);
		}
		else if (door1_open_reach_count == 2)
		{
			lock_state_ctrl(MON_CH_DOOR1, false);
		}
		else if (door1_open_reach_count == 3)
		{
			lock_state_ctrl(MON_CH_DOOR1, true);
		}
		else if (door1_open_reach_count == 4)
		{
			lock_state_ctrl(MON_CH_DOOR1, false);
			door1_open_reach_count = 0;
			++count;
			if(count == 2)
			{
				count = 0;
				door1_power = true;
				// lv_task_del(task);
				usleep(100*1000);
				break;
			}
		}
		usleep(100*1000);
	}
}

// 开启摄像头
static int door2_open_reach_count = 0;
static void monitor_door2_open_reach_task(lv_task_t *task)
{
	uint8_t count = 0;//发两次双脉冲
	while(1)
	{
		++door2_open_reach_count;
		if (door2_open_reach_count == 1)
		{
			lock_state_ctrl(MON_CH_DOOR2, true);
		}
		else if (door2_open_reach_count == 2)
		{
			lock_state_ctrl(MON_CH_DOOR2, false);
		}
		else if (door2_open_reach_count == 3)
		{
			lock_state_ctrl(MON_CH_DOOR2, true);
		}
		else if (door2_open_reach_count == 4)
		{
			lock_state_ctrl(MON_CH_DOOR2, false);
			door2_open_reach_count = 0;
			++count;
			if(count == 2)
			{
				count = 0;
				door2_power = true;
				// lv_task_del(task);
				usleep(100*1000);
				break;
			}
		}
		usleep(100*1000);
	}
}

//hlf:24/10/30 打开直供电门口机1摄像头电源
void open_reach_door1_power()
{
	if (OWNID == 1)
	{
		if (user_data_get()->door1_reach_enable)
		{
			door1_open_reach_count = 0;
			door1_power = true;
			monitor_door1_open_reach_task(NULL);
		}
	}
}

void open_reach_door2_power()
{
	if (OWNID == 1)
	{
		if (user_data_get()->door2_reach_enable)
		{
			door2_open_reach_count = 0;
			door2_power = true;
			monitor_door2_open_reach_task(NULL);
		}
	}
}

void close_reach_door1_power()
{
	if(user_data_get()->door1_reach_enable == false)
		return;

	lock_state_ctrl(MON_CH_DOOR1, true);
	usleep(100 * 1000);
	lock_state_ctrl(MON_CH_DOOR1, false);
	door1_power = false;
	printf("hlf:close door1\n");
}

void close_reach_door2_power()
{
	if(user_data_get()->door2_reach_enable == false)
		return;

	lock_state_ctrl(MON_CH_DOOR2, true);
	usleep(100 * 1000);
	lock_state_ctrl(MON_CH_DOOR2, false);
	door2_power = false;
	printf("hlf:close door2\n");
}


static void close_reach_door_power()
{
	if(!(user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable))
		return;
	MON_CH ch = monitor_channel_get();
	if (ch == MON_CH_DOOR1 && door1_power_get())
	{
		close_reach_door1_power();
	}
	else if (ch == MON_CH_DOOR2 && door2_power_get())
	{
		close_reach_door2_power();
	}
}

/***
**   日期:2022-05-31 08:22:16
**   作者: leo.liu
**   函数作用：校验intercom和
**   参数说明:
***/
static bool intercom_uart_check_sum(char *buf)
{
	unsigned char checknum = (buf[0] + buf[1] + buf[2]) & 0xFF;
	if (buf[0] == OWNID)
	{
		// printf(" checksum error : receive owd id : %d \n", OWNID);
		return false;
	}
	else if (buf[1] != OWNID && buf[1] != CODE_ALL_ID)
	{
		// printf("checksum error :send to id : %d \n\r",buf[1]);
		return false;
	}
	else if (checknum != buf[3])
	{
		// printf("checksum error : check number error \n\r");
		return false;
	}
	/* else if ((!EnterSystemStatus) &&
		 (buf[2] != CMD_ALARM_GET_STATUS ||
		  buf[2] != CMD_ALARM_SENSOR1 ||
		  buf[2] != CMD_ALARM_SENSOR2 ||
		  buf[2] != CMD_DATA_REBOOT))
	{
		return FALSE;
	} */
	return true;
}

/***
**   日期:2022-05-31 08:16:24
**   作者: leo.liu
**   函数作用：读取串口格式命令
**   参数说明:
***/
static bool intercom_cmd_read(char *buffer, int size)
{
	if (uart_read(intercom_uart_fd, &buffer[0], 1) < 0)
	{
		return false;
	}
	if ((buffer[0] == CODE_START) && (uart_read(intercom_uart_fd, &buffer[1], 5) == 5))
	{
		if ((buffer[5] == CODE_STOP) && (intercom_uart_check_sum(&buffer[1]) == true))
		{
			return true;
		}
	}
	return false;
}

/***
**   日期:2022-05-31 08:39:46
**   作者: leo.liu
**   函数作用：发送命令处理
**   参数说明:
***/
static void intercom_uart_event_send(unsigned int id, unsigned int cmd)
{
	lv_msg_send_cmd(MSG_EVENT_CMD_INTERCOM, id, cmd);
}

/***
**   日期:2022-06-18 09:40:03
**   作者: leo.liu
**   函数作用：处理时间同步
**   参数说明:
***/
static void intercom_time_sync_receive(void)
{
	usleep(10 * 1000);
	USER_INTERCOM_TM inter_tm;
	uart_read(intercom_uart_fd, (char *)&inter_tm, sizeof(USER_INTERCOM_TM));
	printf("%d %d %d %d %d %d \n", inter_tm.tm_year, inter_tm.tm_mon, inter_tm.tm_mday, inter_tm.tm_hour, inter_tm.tm_min, inter_tm.tm_sec);
	struct tm tm;
	tm.tm_year = inter_tm.tm_year;
	tm.tm_mon = inter_tm.tm_mon;
	tm.tm_mday = inter_tm.tm_mday;
	tm.tm_hour = inter_tm.tm_hour;
	tm.tm_min = inter_tm.tm_min;
	tm.tm_sec = inter_tm.tm_sec;
	if (user_time_valid_check(&tm) == true)
	{
		user_time_set(&tm);
	}
}
/***
**   日期:2022-05-31 08:27:58
**   作者: leo.liu
**   函数作用：处理户户通命令
**   参数说明:
***/
static void intercom_uart_cmd_proc(const char *buf)
{
	char send_id = buf[1];
	char cmd = buf[3];
	if (cmd == CMD_DATA_TIMESET)
	{
		intercom_time_sync_receive();
	}
	else
	{
		intercom_uart_event_send(send_id, cmd);
	}
}

/***
**   日期:2022-05-30 18:02:20
**   作者: leo.liu
**   函数作用：intercom接收任务
**   参数说明:
***/
static void *intercom_receive_task(void *arg)
{
	printf("***** intercom task create sccess ! *****\n");
	char buffer[6] = {0};
	unsigned int intercom_query_count = 0;
	while (1)
	{
		if (intercom_cmd_read(buffer, 6) == true)
		{
			intercom_uart_cmd_proc(buffer);
		}
		else if ((intercom_query_count++) > 100)
		{
			intercom_query_count = 0;
			intercom_uart_event_send(OWNID, CMD_INTERPHONE_QUERY);
		}
		usleep(1000 * 1);
	}
	return NULL;
}
/***
**   日期:2022-05-30 17:54:02
**   作者: leo.liu
**   函数作用：初始化intercom
**   参数说明:
***/
bool intercom_init(void)
{
	intercom_uart_fd = uart_open("ttySAK2", 9600, 8, 1, 'n');
	if (intercom_uart_fd < 0)
	{
		printf("open ttySAK2 faild \n");
		usleep(1000 * 1000);
		return false;
	}
	pthread_t thread_t;
	layout_intercom_event_callback_register(intercom_event_cmd_process);
	pthread_create(&thread_t, user_pthread_atter_get(), intercom_receive_task, NULL);
	return true;
}
/************************************************************************ intercom 通用接口 ***********************************************************************/
/*****  主机id *****/
static int intercom_mastar_id = 0;
/***
**   日期:2022-05-31 11:52:01
**   作者: leo.liu
**   函数作用：设置主机id
**   参数说明:
***/
void intercom_mastar_id_set(int id)
{
	intercom_mastar_id = id;
}
/***
**   日期:2022-05-31 11:52:01
**   作者: leo.liu
**   函数作用：获取主机id
**   参数说明:
***/
int intercom_mastar_id_get(void)
{
	return intercom_mastar_id;
}
/*****  busy变量 *****/
static bool intercom_data_busy = false;
/***
**   日期:2022-05-31 14:13:46
**   作者: leo.liu
**   函数作用：使能busy
**   参数说明:
***/
void intercom_data_busy_enbale(bool en)
{
	intercom_data_busy = en;
}

/***
**   日期:2022-05-31 14:13:55
**   作者: leo.liu
**   函数作用：获取状态
**   参数说明:
***/
bool intercom_data_busy_get(void)
{
	return intercom_data_busy;
}
/***
**   日期:2022-06-02 08:36:31
**   作者: leo.liu
**   函数作用：busy解除心跳包
**   参数说明:
***/
static unsigned int intercom_busy_ack_mask = 0x00;
void intercom_busy_ack_mask_set(unsigned int mask)
{
	intercom_busy_ack_mask = mask;
}

unsigned int intercom_busy_ack_mask_get(void)
{
	return intercom_busy_ack_mask;
}

/***
**   日期:2022-06-02 08:49:58
**   作者: leo.liu
**   函数作用：忙定时器处理
**   参数说明:
***/
static lv_task_t *intercom_busy_timer_ptask = NULL;

/***
**   日期:2022-06-02 08:51:46
**   作者: leo.liu
**   函数作用：定时器任务
**   参数说明:
***/
static void intercom_busy_timer_task(lv_task_t *task_t)
{
	LOG_WHITE(" CMD DATA BUSY UNACK \n");
	intercom_cmd_send(OWNID, CMD_DATA_BUSY_UNACK);
	intercom_busy_timer_del();
}
/***
**   日期:2022-06-02 08:50:45
**   作者: leo.liu
**   函数作用：删除定时器
**   参数说明:
***/
void intercom_busy_timer_del(void)
{
	if (intercom_busy_timer_ptask != NULL)
	{
		lv_task_del(intercom_busy_timer_ptask);
		intercom_busy_timer_ptask = NULL;
	}
}
/***
**   日期:2022-06-02 08:50:16
**   作者: leo.liu
**   函数作用：开启intercom busy定时器
**   参数说明:
***/
void intercom_busy_timer_start(unsigned int time)
{
	intercom_busy_timer_del();
	extern lv_task_t *lv_task_create(lv_task_cb_t task_xcb, uint32_t period, lv_task_prio_t prio, void *user_data);
	intercom_busy_timer_ptask = lv_task_create(intercom_busy_timer_task, time, LV_TASK_PRIO_MID, NULL);
}
/************************************************************************** 接收处理范围 **************************************************************************/

/***
**   日期:2022-05-31 09:01:17
**   作者: leo.liu
**   函数作用：intercom 发送呼叫命令
**   参数说明:
***/
static bool intercom_intercom_call_receive_event(unsigned int send_id)
{
	if (cur_layout_get() == pLAYOUT(monitor))
	{
		return false;
	}

	intercom_mastar_id = send_id;
	standby_timer_restart(true);

	layout_intercom_call_mask_set(0x01 << (send_id - 1));
	goto_layout(pLAYOUT(intercom_in));

	Interphone_delay();
	intercom_cmd_send(send_id, CMD_INTERPHONE_JOIN);
	return true;
}

/***
**   日期:2022-05-31 11:25:29
**   作者: leo.liu
**   函数作用：加入call的行列
**   参数说明:
***/
static bool intercom_intercom_join_receive_event(unsigned int send_id)
{
	unsigned int mask = layout_intercom_call_mask_get();
	if (mask & (0x01 << (send_id - 1)))
	{
		mask |= 0x10 << (send_id - 1);
		layout_intercom_call_mask_set(mask);
		printf("intercom call mask:%04x \n", mask);
	}

	if (cur_layout_get() == pLAYOUT(intercom))
	{
		goto_layout(pLAYOUT(intercom_out));
	}

	return true;
}

/***
**   日期:2022-05-31 11:44:14
**   作者: leo.liu
**   函数作用:同意通话
**   参数说明:
***/
static bool intercom_intercom_answer_receive_event(unsigned int send_id)
{
	LOG_BLUE("intercom_intercom_answer_receive_event\n");
	const layout *playout = cur_layout_get();
	if ((playout != pLAYOUT(intercom_out)) && (playout != pLAYOUT(intercom_talk)) && (playout != pLAYOUT(intercom)))
	{
		return false;
	}

	if (OWNID == intercom_mastar_id)
	{
		unsigned int mask = layout_intercom_call_mask_get();
		if ((mask & 0xF00) == 0x00)
		{
			goto_layout(pLAYOUT(intercom_talk));
		}
		mask |= (0x0111 << (send_id - 1));
		layout_intercom_call_mask_set(mask);
		printf("intercom call mask:%03x \n", mask);
	}

	return true;
}

/***
**   日期:2022-05-31 14:11:31
**   作者: leo.liu
**   函数作用：接收到busy
**   参数说明:
***/
static bool intercom_data_busy_receive_event(unsigned int send_id)
{
	intercom_data_busy_enbale(true);
	layout_intercom_call_mask_set(0x00);
	const layout *cur_p = cur_layout_get();
	if (OWNID != 1)
	{
		video_switch_enable(MON_CH_INTERCOM, 0x02);

		if (cur_p == pLAYOUT(monitor) || cur_p == pLAYOUT(intercom))
		{
			LOG_WHITE("从机接收到 BUSY 返回HOME\n");
			goto_layout(pLAYOUT(home));

			return true;
		}
	}
	else
	{

		if ((cur_p == pLAYOUT(close)) && (user_data_get()->motion.enable == true))
		{
			goto_layout(pLAYOUT(close));
		}
	}
	if (cur_p == pLAYOUT(playback) || cur_p == pLAYOUT(playback_photo) || cur_p == pLAYOUT(playback_video)) // hlf
	{
		goto_layout(pLAYOUT(home));
	}
	return true;
}

/***
**   日期:2022-05-31 15:13:29
**   作者: leo.liu
**   函数作用：释放数据总线
**   参数说明:
***/
bool intercom_data_release_receive_event(unsigned int send_id)
{

	hook_pin_level_set(GPIO_LEVEL_HIGH);

	const layout *playout = cur_layout_get();
	if (playout != pLAYOUT(monitor) && playout != pLAYOUT(tuya))
	{
		intercom_data_busy_enbale(false);
		intercom_mastar_id_set(0x00);
		layout_intercom_call_mask_set(0x00);
		monitor_enter_mask_set(MON_ENTER_NONE);
		door_audio_talk(AUDIO_CH_CLOSE);
		/*****  关闭锁 *****/
		monitor_unlcok_close();
	}
	if ((playout != pLAYOUT(alarm)) && (alarm_trigger_check() == true))
	{
		return true;
	}

	if ((playout == pLAYOUT(intercom)) || (playout == pLAYOUT(intercom_in)) || (playout == pLAYOUT(intercom_out)) || (playout == pLAYOUT(intercom_talk)))
	{
		goto_layout(pLAYOUT(home));
		return true;
	}

	if (playout == pLAYOUT(alarm))
	{
		power_amplifier_enable(true);
	}
	else if ((playout == pLAYOUT(playback_video)) && (video_play_status_get() == VIDEO_PLAY_STATE_PLAY))
	{
		power_amplifier_enable(true);
	}
	else if (playout != pLAYOUT(monitor) && playout != pLAYOUT(playback_video) && playout != pLAYOUT(tuya))
	{
		LOG_BLUE("close monitor \n");
		monitor_close();
		close_reach_door_power();
	}
	return true;
}

static bool intercom_intercom_quit_receive_event(unsigned int send_id)
{
#if 0
	if (send_id == intercom_mastar_id)
	{
		intercom_data_busy_enbale(false);
		door_audio_talk(AUDIO_CH_CLOSE);
		goto_layout(pLAYOUT(home));
	}
	else if (OWNID == intercom_mastar_id)
	{
		unsigned int mask = layout_intercom_call_mask_get();
		unsigned int mk = (0x100 << (send_id - 1)) & mask;

		/*****  mk不等于，说明处于通话状态 *****/
		if (mk)
		{
			layout_intercom_call_mask_set(0x00);
			intercom_data_busy_enbale(false);
			door_audio_talk(AUDIO_CH_CLOSE);
			goto_layout(pLAYOUT(home));
		}
		else
		{
			if ((cur_layout_get() == pLAYOUT(monitor)))
			{
				if (OWNID == 1)
					mask &= ~(0xE << (send_id - 1));
			}
			else
			{
				mask &= ~(0x11 << (send_id - 1));
				layout_intercom_call_mask_set(mask);

				if (!(mask & 0x110))
				{
					intercom_data_busy_enbale(false);
					door_audio_talk(AUDIO_CH_CLOSE);
					goto_layout(pLAYOUT(home));
				}
			}
		}
	}
#endif
	if (send_id == intercom_mastar_id)
	{
		intercom_data_busy_enbale(false);
		door_audio_talk(AUDIO_CH_CLOSE);
		goto_layout(pLAYOUT(home));
	}
	else if (OWNID == intercom_mastar_id)
	{
		unsigned int mask = layout_intercom_call_mask_get();
		unsigned int mk = (0x100 << (send_id - 1)) & mask;

		/*****  mk不等于，说明处于通话状态 *****/
		if (mk)
		{

			intercom_data_busy_enbale(false);
			door_audio_talk(AUDIO_CH_CLOSE);
			goto_layout(pLAYOUT(home));
		}
		else
		{
			mask &= ~(0x111 << (send_id - 1));
			layout_intercom_call_mask_set(mask);

			if (mask == 0)
			{
				intercom_data_busy_enbale(false);
				door_audio_talk(AUDIO_CH_CLOSE);
				goto_layout(pLAYOUT(home));
			}
		}
	}

	return true;
}

static bool intercom_monitor_door_enter_receive_event(unsigned int send_id)
{
	/*****  id1发送cctv1/2的信号状态 *****/
	// intercom_cctv_signale_state_send(CODE_ALL_ID, MON_CH_CCTV1);
	// intercom_cctv_signale_state_send(CODE_ALL_ID, MON_CH_CCTV2);

	if (intercom_data_busy_get() == true)
	{
		LOG_WHITE("设备忙碌 禁止分机进入监控 \n");
		goto_layout(pLAYOUT(home));
		return false;
	}

	if (cur_layout_get() == pLAYOUT(close) && user_data_get()->motion.enable == true)
	{
		LOG_WHITE("分机申请进入监控,主机处于待机界面 并打开了移动侦测功能\n");
		//hlf:主机再待机页启动移动侦测的时候，分级进监控退出待机页会发送一个关闭脉冲和进监控发4个脉冲混合在一起
		monitor_enter_mask_set(MON_ENTER_MANUAL_DOOR);

		goto_layout(pLAYOUT(home));
	}

	monitor_enter_mask_set(MON_ENTER_MANUAL_DOOR);
	if (monitor_valid_channel_check(MON_CH_DOOR1) == true)
	{
		monitor_channel_set(MON_CH_DOOR1);
		intercom_audio_enable(AUDIO_CH_DOOR1);
		intercom_cmd_send(send_id, CMD_MONITOR_DOOR1);
		//hlf:24/10/28
		if (OWNID == 1)
		{
			if (user_data_get()->door1_reach_enable)
			{
				door1_open_reach_count = 0;
				monitor_door1_open_reach_task(NULL);
			}
		}
	}
	else if (monitor_valid_channel_check(MON_CH_DOOR2) == true)
	{
		monitor_channel_set(MON_CH_DOOR2);
		intercom_audio_enable(AUDIO_CH_DOOR2);
		intercom_cmd_send(send_id, CMD_MONITOR_DOOR2);
		//hlf:24/10/28
		if (OWNID == 1)
		{
			if (user_data_get()->door2_reach_enable)
			{
				door2_open_reach_count = 0;
				monitor_door2_open_reach_task(NULL);
			}
		}
	}

	monitor_open(false, 0x02);
	return true;
}

static bool intercom_monitor_enter_door1_receive_event(unsigned int send_id)
{
	const layout *p = cur_layout_get();
	if (p == pLAYOUT(home) || p == pLAYOUT(close))//hlf:11.2
	{
		intercom_mastar_id_set(OWNID);
		monitor_channel_set(MON_CH_DOOR1);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		monitor_enter_mask_set(MON_ENTER_MANUAL_DOOR);
		goto_layout(pLAYOUT(monitor));
	}
	else if (p == pLAYOUT(setting_display))
	{
		monitor_channel_set(MON_CH_DOOR1);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		monitor_enter_mask_set(MON_ENTER_DISPLAY);
		goto_layout(pLAYOUT(adj_display));
	}
	return true;
}
static bool intercom_monitor_enter_door2_receive_event(unsigned int send_id)
{
	const layout *p = cur_layout_get();
	if (p == pLAYOUT(home))
	{
		intercom_mastar_id_set(OWNID);
		monitor_channel_set(MON_CH_DOOR2);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		monitor_enter_mask_set(MON_ENTER_MANUAL_DOOR);
		goto_layout(pLAYOUT(monitor));
	}
	else if (p == pLAYOUT(setting_display))
	{
		monitor_channel_set(MON_CH_DOOR2);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		monitor_enter_mask_set(MON_ENTER_DISPLAY);
		goto_layout(pLAYOUT(adj_display));
	}
	return true;
}

static bool intercom_monitor_switch_door1_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		if (monitor_valid_channel_check(MON_CH_DOOR1) == false)
		{
			LOG_RED("channel door1 is invalid \n");
			return false;
		}

		close_reach_door_power();
		// hlf:24/10/28
		if (user_data_get()->door1_reach_enable)
		{
			usleep(100*1000);
			door1_open_reach_count = 0;
			monitor_door1_open_reach_task(NULL);
		}

		intercom_cmd_send(send_id, CMD_SWITCH_DOOR1);
		usleep(50 * 1000);
		monitor_channel_set(MON_CH_DOOR1);
		// intercom_audio_enable(AUDIO_CH_DOOR1);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		monitor_channel_set(MON_CH_DOOR1);
		extern void layout_monitor_door_swap_btn_up(lv_obj_t * obj);
		layout_monitor_door_swap_btn_up(NULL);
	}

	return true;
}

static bool intercom_monitor_switch_door2_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		close_reach_door_power();
		// hlf:24/10/28
		if (user_data_get()->door2_reach_enable)
		{
			usleep(100*1000);
			door1_open_reach_count = 0;
			monitor_door2_open_reach_task(NULL);
		}

		intercom_cmd_send(send_id, CMD_SWITCH_DOOR2);
		usleep(50 * 1000);
		monitor_channel_set(MON_CH_DOOR2);
		// intercom_audio_enable(AUDIO_CH_DOOR2);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{

		monitor_channel_set(MON_CH_DOOR2);
		extern void layout_monitor_door_swap_btn_up(lv_obj_t * obj);
		layout_monitor_door_swap_btn_up(NULL);
	}
	return true;
}
static bool intercom_monitor_switch_cctv1_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		close_reach_door_power();
		intercom_cmd_send(send_id, CMD_SWITCH_CCTV1);
		usleep(50 * 1000);
		monitor_channel_set(MON_CH_CCTV1);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		extern void layout_monitor_cctv_swap_btn_up(lv_obj_t * obj);
		layout_monitor_cctv_swap_btn_up(NULL);
	}
	return true;
}
static bool intercom_monitor_switch_cctv2_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{

		intercom_cmd_send(send_id, CMD_SWITCH_CCTV2);
		usleep(50 * 1000);
		monitor_channel_set(MON_CH_CCTV2);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		extern void layout_monitor_cctv_swap_btn_up(lv_obj_t * obj);
		layout_monitor_cctv_swap_btn_up(NULL);
	}
	return true;
}

static bool intercom_monitor_cctv_enter_receive_event(unsigned int send_id)
{

	if (cur_layout_get() == pLAYOUT(close) && user_data_get()->motion.enable == true)
	{
		LOG_WHITE("分机申请进入监控,主机处于待机界面 并打开了移动侦测功能\n");
		goto_layout(pLAYOUT(home));
	}

	monitor_enter_mask_set(MON_ENTER_MANUAL_CCTV);
	if (monitor_valid_channel_check(MON_CH_CCTV1) == true)
	{
		monitor_channel_set(MON_CH_CCTV1);
		intercom_cmd_send(send_id, CMD_MONITOR_CCTV1);
	}
	else
	{
		monitor_channel_set(MON_CH_CCTV2);
		intercom_cmd_send(send_id, CMD_MONITOR_CCTV2);
	}

	monitor_open(false, 0x02);
	return true;
}
static bool intercom_monitor_enter_cctv1_receive_event(unsigned int send_id)
{
	const layout *p = cur_layout_get();
	if (p != pLAYOUT(home))
	{
		return false;
	}
	// monitor_valid_channel_set(MON_CH_CCTV1, true);

	intercom_mastar_id_set(OWNID);
	monitor_channel_set(MON_CH_CCTV1);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
	monitor_enter_mask_set(MON_ENTER_MANUAL_CCTV);
	goto_layout(pLAYOUT(monitor));
	return true;
}
static bool intercom_monitor_enter_cctv2_receive_event(unsigned int send_id)
{
	const layout *p = cur_layout_get();
	if (p != pLAYOUT(home))
	{
		return false;
	}
	// monitor_valid_channel_set(MON_CH_CCTV2, true);

	intercom_mastar_id_set(OWNID);
	monitor_channel_set(MON_CH_CCTV2);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
	monitor_enter_mask_set(MON_ENTER_MANUAL_CCTV);
	goto_layout(pLAYOUT(monitor));
	return true;
}

static bool intercom_monitor_door_to_cctv1_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		intercom_cmd_send(send_id, CMD_DOORTOCCTV1);
		monitor_channel_set(MON_CH_CCTV1);

		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		extern void layout_monitor_cctv_swap_btn_up(lv_obj_t * obj);
		layout_monitor_cctv_swap_btn_up(NULL);
	}
	return true;
}
static bool intercom_monitor_door_to_cctv2_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		if (monitor_valid_channel_check(MON_CH_CCTV2) == false)
		{
			return false;
		}
		intercom_cmd_send(send_id, CMD_DOORTOCCTV2);
		monitor_channel_set(MON_CH_CCTV1);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		extern void layout_monitor_cctv_swap_btn_up(lv_obj_t * obj);
		layout_monitor_cctv_swap_btn_up(NULL);
	}
	return true;
}
static bool intercom_monitor_cctv_to_door1_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		monitor_channel_set(MON_CH_DOOR1);
		intercom_cmd_send(send_id, CMD_CCTVTODOOR1);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		extern void layout_monitor_cctv_swap_btn_up(lv_obj_t * obj);
		layout_monitor_cctv_swap_btn_up(NULL);
	}
	return true;
}
static bool intercom_monitor_cctv_to_door2_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		monitor_channel_set(MON_CH_DOOR2);
		intercom_cmd_send(send_id, CMD_CCTVTODOOR2);
		monitor_open(false, 0x02);
	}
	else if (cur_layout_get() == pLAYOUT(monitor))
	{
		extern void layout_monitor_cctv_swap_btn_up(lv_obj_t * obj);
		layout_monitor_cctv_swap_btn_up(NULL);
	}
	return true;
}

static bool intercom_monitor_cctv1_signal_true_receive_event(unsigned int send_id)
{
	// monitor_valid_channel_set(MON_CH_CCTV1, true);
	return true;
}
static bool intercom_monitor_cctv1_signal_false_receive_event(unsigned int send_id)
{
	// monitor_valid_channel_set(MON_CH_CCTV1, false);
	return true;
}
static bool intercom_monitor_cctv2_signal_true_receive_event(unsigned int send_id)
{

	// monitor_valid_channel_set(MON_CH_CCTV2, true);
	return true;
}

static bool intercom_monitor_cctv2_signal_false_receive_event(unsigned int send_id)
{
	// monitor_valid_channel_set(MON_CH_CCTV2, false);
	return true;
}

static bool intercom_monitor_door1_call_recevice_event(unsigned int send_id)
{
	MON_ENTER_FLG flag = monitor_enter_mask_get();
	if (flag == MON_ENTER_TALK)
	{
		monitor_channel_set(MON_CH_DOOR1);
		monitor_open(false, 0x02);
	}
	else
	{
		lv_msg_send_cmd(MSG_EVENT_CMD_DOOR1_CALL, 0, 0);
		if ((flag != MON_ENTER_CALL) || (cur_layout_get() == pLAYOUT(monitor)))
		{
			Interphone_delay();
			intercom_cmd_send(send_id, CMD_DOOR_CALL_JOIN);
		}
	}
	return true;
}
static bool intercom_monitor_door2_call_recevice_event(unsigned int send_id)
{
	MON_ENTER_FLG flag = monitor_enter_mask_get();
	if (flag == MON_ENTER_TALK)
	{
		monitor_channel_set(MON_CH_DOOR2);
		monitor_open(false, 0x02);
	}
	else
	{
		lv_msg_send_cmd(MSG_EVENT_CMD_DOOR2_CALL, 0, 0);
		if ((flag != MON_ENTER_CALL) || (cur_layout_get() == pLAYOUT(monitor)))
		{
			Interphone_delay();
			intercom_cmd_send(send_id, CMD_DOOR_CALL_JOIN);
		}
	}
	return true;
}
static bool intercom_monitor_call_join_receive_event(unsigned int send_id)
{
	if (OWNID != 1)
	{
		return false;
	}
	unsigned int mask = layout_intercom_call_mask_get();
	mask |= 0x01 << (send_id - 1);
	mask |= 0x01;
	layout_intercom_call_mask_set(mask);
	MON_CH cur_ch = monitor_channel_get();
	if(cur_ch == MON_CH_DOOR1){
		intercom_audio_enable(AUDIO_CH_DOOR1);
	}else{
		intercom_audio_enable(AUDIO_CH_DOOR2);
	}
	printf("monitor call join:%03x \n", mask);
	return true;
}
static bool intercom_monitor_call_quit_receive_event(unsigned int send_id)
{
	unsigned int mask = layout_intercom_call_mask_get();
	mask &= ~(0x01 << (send_id - 1));
	mask &= 0x0F;
	printf("monitor call quit:%03x \n", mask);
	layout_intercom_call_mask_set(mask);

	if ((mask == 0) && (tuya_api_app_preview_check() == false))
	{
		door_audio_talk(AUDIO_CH_CLOSE);
		monitor_unlcok_close();
		monitor_close();

		monitor_enter_mask_set(MON_ENTER_NONE);
		intercom_mastar_id_set(0);
		intercom_data_busy_enbale(false);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
		alarm_trigger_check();
		close_reach_door_power();
	}
	return true;
}
static bool intercom_monitor_door1_in_call_recevice_event(unsigned int send_id)
{
	MON_CH ch = monitor_channel_get();
	if (ch != MON_CH_DOOR1)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_DOOR_CALL_JOIN);
	}
	lv_msg_send_cmd(MSG_EVENT_CMD_DOOR1_CALL, 0, 0);

	return true;
}
static bool intercom_monitor_door2_in_call_recevice_event(unsigned int send_id)
{
	MON_CH ch = monitor_channel_get();
	if (ch != MON_CH_DOOR2)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_DOOR_CALL_JOIN);
	}
	lv_msg_send_cmd(MSG_EVENT_CMD_DOOR2_CALL, 0, 0);

	return true;
}
static bool intercom_monitor_call_answer_recevice_event(unsigned int send_id)
{

	LOG_WHITE("monitor call answer and set intercom to busy...\n");
	intercom_data_busy_enbale(true);
	layout_intercom_call_mask_set(MON_ENTER_TALK);
	door_audio_talk(AUDIO_CH_CLOSE);

	hook_pin_level_set(GPIO_LEVEL_LOW);

	if (cur_layout_get() == pLAYOUT(monitor))
	{
		goto_layout(pLAYOUT(home));
	}

	return true;
}
static bool intercom_monitor_call_door1_audio_recevice_event(unsigned int send_id)
{
	unsigned int mask = layout_intercom_call_mask_get();
	if (OWNID == 1)
	{
		mask &= ~(0x01 << (send_id - 1));
		layout_intercom_call_mask_set(mask);
		video_switch_enable(MON_CH_DOOR1, 0x02);

		hook_pin_level_set(GPIO_LEVEL_LOW);
	}
	else
	{
		video_switch_enable(MON_CH_INTERCOM, 0x02);
	}

	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if (flg != MON_ENTER_TALK)
	{
		monitor_enter_mask_set(MON_ENTER_TALK);
		ringplay_play_stop();
	}
	LOG_WHITE("monitor call door 1 audio answer and set intercom to busy...\n");
	intercom_data_busy_enbale(true);
	if (cur_layout_get() == pLAYOUT(monitor))
	{
		goto_layout(pLAYOUT(home));
	}
	intercom_audio_enable(AUDIO_CH_DOOR1);
	return true;
}
static bool intercom_monitor_call_door2_audio_recevice_event(unsigned int send_id)
{
	unsigned int mask = layout_intercom_call_mask_get();
	if (OWNID == 1)
	{
		mask &= ~(0x01 << (send_id - 1));
		layout_intercom_call_mask_set(mask);
		video_switch_enable(MON_CH_DOOR2, 0x02);

		hook_pin_level_set(GPIO_LEVEL_LOW);
	}
	else
	{
		video_switch_enable(MON_CH_INTERCOM, 0x02);
	}

	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if (flg != MON_ENTER_TALK)
	{
		monitor_enter_mask_set(MON_ENTER_TALK);
		ringplay_play_stop();
	}

	LOG_WHITE("monitor call door 2 audio answer and set intercom to busy...\n");
	intercom_data_busy_enbale(true);
	if (cur_layout_get() == pLAYOUT(monitor))
	{
		goto_layout(pLAYOUT(home));
	}

	intercom_audio_enable(AUDIO_CH_DOOR2);
	return true;
}

static lv_task_t *close_door_task_t = NULL;

void cmd_close_door_task(lv_task_t *task_t)
{
	LOG_WHITE("close that shit door[%d] now!\n", (MON_CH)task_t->user_data);

	lock_state_ctrl((MON_CH)task_t->user_data, false);

	lv_task_del(task_t);
	close_door_task_t = NULL;
}

/*************************************************************************
 * @brief  接收到开门1 的指令
 * @date   2022-10-09 11:44
 * @author xiaoele
 **************************************************************************/
static bool intercom_monitor_open_door1_lock_recevice_event(unsigned int send_id)
{
	lock_state_ctrl(MON_CH_DOOR1, true);

	if (close_door_task_t != NULL)
	{
		lv_task_del(close_door_task_t);
		close_door_task_t = NULL;
	}

	close_door_task_t = lv_layout_task_create(cmd_close_door_task, user_data_get()->etc.door_1_open_time * 1000, LV_TASK_PRIO_MID, (void *)MON_CH_DOOR1);
	return true;
}

/*************************************************************************
 * @brief  接收到开门2 的指令
 * @date   2022-10-09 11:44
 * @author xiaoele
 **************************************************************************/
static bool intercom_monitor_open_door2_lock_recevice_event(unsigned int send_id)
{

	lock_state_ctrl(MON_CH_DOOR2, true);

	if (close_door_task_t != NULL)
	{
		lv_task_del(close_door_task_t);
		close_door_task_t = NULL;
	}

	close_door_task_t = lv_layout_task_create(cmd_close_door_task, user_data_get()->etc.door_2_open_time * 1000, LV_TASK_PRIO_MID, (void *)MON_CH_DOOR2);

	return true;
}

static bool intercom_monitor_door_unlock_close_recevice_event(unsigned int send_id)
{
	monitor_unlcok_close();
	return true;
}
static bool intercom_data_reboot_receive_event(unsigned int send_id)
{
	intercom_mastar_id_set(0x00);
	intercom_data_busy_enbale(false);
	monitor_enter_mask_set(MON_ENTER_NONE);
	monitor_enter_mask_set(0x00);
	door_audio_talk(AUDIO_CH_CLOSE);
	monitor_unlcok_close();
	const layout *playout = cur_layout_get();
	if ((playout == pLAYOUT(intercom)) || (playout == pLAYOUT(intercom_in)) || (playout == pLAYOUT(intercom_out)) || (playout == pLAYOUT(intercom_talk)))
	{
		goto_layout(pLAYOUT(home));
	}
	return true;
}
static bool intercom_alarm_sensor_1_receive_event(unsigned int send_id)
{
	lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR1_TRIGGER, 0, 0);
	return true;
}

static bool intercom_alarm_sensor_2_receive_event(unsigned int send_id)
{
	lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR2_TRIGGER, 0, 0);
	return true;
}
static bool intercom_alarm_sensor_quit_receive_event(unsigned int send_id)
{
	const layout *p = cur_layout_get();
	user_data_get()->alarm.alarm_1_trigger = false;
	user_data_get()->alarm.alarm_2_trigger = false;
	if (p == pLAYOUT(alarm))
	{
		goto_layout(pLAYOUT(home));
	}
	return true;
}
static bool intercom_alarm_sensor_stop_receive_event(unsigned int send_id)
{
	printf("You don't do anything \n");
	return true;
}
static bool intercom_alarm_sensor_1_again_receive_event(unsigned int send_id)
{
	lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR1_TRIGGER, 0, 0);
	return true;
}
static bool intercom_alarm_sensor_2_again_receive_event(unsigned int send_id)
{
	lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR2_TRIGGER, 0, 0);
	return true;
}
static bool intercom_alarm_ring_stop_receive_event(unsigned int send_id)
{
	ringplay_play_stop();
	return true;
}
static bool intercom_monitor_fast_mode_receive_event(unsigned int send_id)
{
	if (OWNID == 1)
	{
		unsigned int mask = (0x01 << (send_id - 1));
		layout_intercom_call_mask_set(mask);
	}
	monitor_enter_mask_set(MON_ENTER_TALK);

	LOG_WHITE("monitor fast mode audio answer and set intercom to busy...\n");
	intercom_data_busy_enbale(true);
	if (cur_layout_get() == pLAYOUT(monitor))
	{
		goto_layout(pLAYOUT(monitor));
	}
	return true;
}
static bool intercom_alarm_status_get_receive_event(unsigned int send_id)
{
	if (OWNID != 1)
	{
		return false;
	}
	if (user_data_get()->alarm.alarm_1_trigger == true)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR1);
	}
	if (user_data_get()->alarm.alarm_2_trigger == true)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR2);
	}
	return true;
}

static bool intercom_montior_busy_ack_receive_event(unsigned int send_id)
{
	const layout *p = cur_layout_get();
	if ((p == pLAYOUT(intercom)) || (p == pLAYOUT(intercom_out)) || (p == pLAYOUT(intercom_in)) || (p == pLAYOUT(intercom_talk)) || (p == pLAYOUT(monitor)) || (p == pLAYOUT(tuya)))
	{
		Interphone_delay();
		intercom_cmd_send(send_id, CMD_DATA_BUSY_NORMAL);
	}
	else
	{
		Interphone_delay();
		intercom_cmd_send(send_id, CMD_DATA_BUSY_UNACK);
	}
	return true;
}
static bool intercom_montior_busy_unack_receive_event(unsigned int send_id)
{
	unsigned int mask = intercom_busy_ack_mask_get();
	LOG_CYAN("mask:0x%x\n", mask);

	mask |= 0x01 << (send_id);
	LOG_CYAN(" set mask:0x%x\n", mask);

	intercom_busy_ack_mask_set(mask);
	unsigned int loc_mask = (0x0F & (~(0x01 << (OWNID - 1))));
	LOG_CYAN("loc_mask:0x%x\n", loc_mask);

	if (loc_mask == mask)
	{
		intercom_busy_ack_mask_set(0x00);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
		intercom_data_release_receive_event(send_id);
	}

	return true;
}

static bool intercom_montior_busy_normal_receive_event(unsigned int send_id)
{
	intercom_busy_ack_mask_set(0x00);
	intercom_busy_timer_del();
	return true;
}

static bool intercom_busy_status_check(void)
{
	if (intercom_data_busy_get() == false)
	{
		return false;
	}
	if (monitor_enter_mask_get() == MON_ENTER_CALL)
	{
		return false;
	}
	const layout *p = cur_layout_get();
	if ((p == pLAYOUT(intercom)) || (p == pLAYOUT(intercom_out)) || (p == pLAYOUT(intercom_in)) || (p == pLAYOUT(intercom_talk)) || (p == pLAYOUT(monitor)))
	{
		return false;
	}
	if (tuya_api_client_num() > 0)
	{
		return false;
	}
	return true;
}

static bool intercom_query_status_receive_event(unsigned int send_id)
{
	if (intercom_busy_status_check() == true)
	{
		if (intercom_busy_timer_ptask == NULL)
		{
			LOG_WHITE("intercom_busy_timer_start(35000)  \n");
			intercom_busy_timer_start(35000);
		}
	}
	else if (monitor_enter_mask_get() != MON_ENTER_CALL)
	{
		intercom_busy_ack_mask_set(0x00);
		intercom_busy_timer_del();
	}
	return true;
}

static const intercom_param_info intercom_receive_handle[] =
	{
		{"CMD_INTERPHONE_CALL", CMD_INTERPHONE_CALL, intercom_intercom_call_receive_event},
		{"CMD_INTERPHONE_JOIN", CMD_INTERPHONE_JOIN, intercom_intercom_join_receive_event},
		{"CMD_INTERPHONE_ANSWER", CMD_INTERPHONE_ANSWER, intercom_intercom_answer_receive_event},
		{"CMD_DATA_BUSY", CMD_DATA_BUSY, intercom_data_busy_receive_event},

		{"CMD_DATA_RELEASE", CMD_DATA_RELEASE, intercom_data_release_receive_event},
		{"CMD_INTERPHONE_QUIT", CMD_INTERPHONE_QUIT, intercom_intercom_quit_receive_event},

		{"CMD_DOOR_ENTER", CMD_DOOR_ENTER, intercom_monitor_door_enter_receive_event},
		{"CMD_MONITOR_DOOR1", CMD_MONITOR_DOOR1, intercom_monitor_enter_door1_receive_event},
		{"CMD_MONITOR_DOOR2", CMD_MONITOR_DOOR2, intercom_monitor_enter_door2_receive_event},
		{"CMD_SWITCH_DOOR1", CMD_SWITCH_DOOR1, intercom_monitor_switch_door1_receive_event},
		{"CMD_SWITCH_DOOR2", CMD_SWITCH_DOOR2, intercom_monitor_switch_door2_receive_event},
		{"CMD_SWITCH_CCTV1", CMD_SWITCH_CCTV1, intercom_monitor_switch_cctv1_receive_event},
		{"CMD_SWITCH_CCTV2", CMD_SWITCH_CCTV2, intercom_monitor_switch_cctv2_receive_event},
		{"CMD_CCTV_ENTER", CMD_CCTV_ENTER, intercom_monitor_cctv_enter_receive_event},
		{"CMD_MONITOR_CCTV1", CMD_MONITOR_CCTV1, intercom_monitor_enter_cctv1_receive_event},
		{"CMD_MONITOR_CCTV2", CMD_MONITOR_CCTV2, intercom_monitor_enter_cctv2_receive_event},
		{"CMD_DOORTOCCTV1", CMD_DOORTOCCTV1, intercom_monitor_door_to_cctv1_receive_event},
		{"CMD_DOORTOCCTV2", CMD_DOORTOCCTV2, intercom_monitor_door_to_cctv2_receive_event},
		{"CMD_CCTVTODOOR1", CMD_CCTVTODOOR1, intercom_monitor_cctv_to_door1_receive_event},
		{"CMD_CCTVTODOOR2", CMD_CCTVTODOOR2, intercom_monitor_cctv_to_door2_receive_event},
		{"CMD_CCTV1_SIGNAL_TRUE", CMD_CCTV1_SIGNAL_TRUE, intercom_monitor_cctv1_signal_true_receive_event},
		{"CMD_CCTV1_SIGNAL_FALSE", CMD_CCTV1_SIGNAL_FALSE, intercom_monitor_cctv1_signal_false_receive_event},
		{"CMD_CCTV2_SIGNAL_TRUE", CMD_CCTV2_SIGNAL_TRUE, intercom_monitor_cctv2_signal_true_receive_event},
		{"CMD_CCTV2_SIGNAL_FALSE", CMD_CCTV2_SIGNAL_FALSE, intercom_monitor_cctv2_signal_false_receive_event},
		{"CMD_DOOR1_CALL", CMD_DOOR1_CALL, intercom_monitor_door1_call_recevice_event},
		{"CMD_DOOR2_CALL", CMD_DOOR2_CALL, intercom_monitor_door2_call_recevice_event},
		{"CMD_DOOR_CALL_JOIN", CMD_DOOR_CALL_JOIN, intercom_monitor_call_join_receive_event},
		{"CMD_DOOR_CALL_QUIT", CMD_DOOR_CALL_QUIT, intercom_monitor_call_quit_receive_event},
		{"CMD_INDOOR1_CALL", CMD_INDOOR1_CALL, intercom_monitor_door1_in_call_recevice_event},
		{"CMD_INDOOR2_CALL", CMD_INDOOR2_CALL, intercom_monitor_door2_in_call_recevice_event},
		{"CMD_INDOOR_CALL_ANSWER", CMD_INDOOR_CALL_ANSWER, intercom_monitor_call_answer_recevice_event},
		{"CMD_DOOR1_AUDIO", CMD_DOOR1_AUDIO, intercom_monitor_call_door1_audio_recevice_event},
		{"CMD_DOOR2_AUDIO", CMD_DOOR2_AUDIO, intercom_monitor_call_door2_audio_recevice_event},
		{"CMD_OPEN_DOOR1", CMD_OPEN_DOOR1, intercom_monitor_open_door1_lock_recevice_event},
		{"CMD_OPEN_DOOR2", CMD_OPEN_DOOR2, intercom_monitor_open_door2_lock_recevice_event},
		{"CMD_CLOSE_THE_DOOR", CMD_CLOSE_THE_DOOR, intercom_monitor_door_unlock_close_recevice_event},

		{"CMD_DATA_REBOOT", CMD_DATA_REBOOT, intercom_data_reboot_receive_event},
		{"CMD_ALARM_SENSOR1", CMD_ALARM_SENSOR1, intercom_alarm_sensor_1_receive_event},
		{"CMD_ALARM_SENSOR2", CMD_ALARM_SENSOR2, intercom_alarm_sensor_2_receive_event},
		{"CMD_ALARM_QUIT", CMD_ALARM_QUIT, intercom_alarm_sensor_quit_receive_event},
		{"CAM_ALARM_STOP", CAM_ALARM_STOP, intercom_alarm_sensor_stop_receive_event},
		{"CMD_ALARM_SENSOR1_AGAIN", CMD_ALARM_SENSOR1_AGAIN, intercom_alarm_sensor_1_again_receive_event},
		{"CMD_ALARM_SENSOR2_AGAIN", CMD_ALARM_SENSOR2_AGAIN, intercom_alarm_sensor_2_again_receive_event},
		{"CMD_ALARM_RING_STOP", CMD_ALARM_RING_STOP, intercom_alarm_ring_stop_receive_event},
		{"CMD_DOOR_FASTMODE", CMD_DOOR_FASTMODE, intercom_monitor_fast_mode_receive_event},
		{"CMD_ALARM_GET_STATUS", CMD_ALARM_GET_STATUS, intercom_alarm_status_get_receive_event},

		{"CMD_DATA_BUSY_ACK", CMD_DATA_BUSY_ACK, intercom_montior_busy_ack_receive_event},
		{"CMD_DATA_BUSY_UNACK", CMD_DATA_BUSY_UNACK, intercom_montior_busy_unack_receive_event},
		{"CMD_DATA_BUSY_NORMAL", CMD_DATA_BUSY_NORMAL, intercom_montior_busy_normal_receive_event},

		{"CMD_INTERPHONE_QUERY", CMD_INTERPHONE_QUERY, intercom_query_status_receive_event},
};

/***
**   日期:2022-05-31 08:47:35
**   作者: leo.liu
**   函数作用：接收intercom，主线程处理任务
**   参数说明:
***/
static bool intercom_event_cmd_process(unsigned int send_id, unsigned int cmd)
{
	int total = sizeof(intercom_receive_handle) / sizeof(intercom_param_info);
	for (int i = 0; i < total; i++)
	{
		if ((cmd == intercom_receive_handle[i].cmd) && (intercom_receive_handle[i].handler != NULL))
		{
			if (cmd != CMD_INTERPHONE_QUERY)
			{
				printf("\033[1;34m"
					   "\n\rReceive Event : ( id%d)  send  CMD -%s  to  ( id%d)\n\r"
					   "\033[0m",
					   send_id, intercom_receive_handle[i].str, OWNID);
			}
			return intercom_receive_handle[i].handler(send_id);
		}
	}
	printf("not find cmd event (%02x ->%d)\n\r", cmd, send_id);
	return false;
}
/************************************************************************** 发送处理范围 **************************************************************************/
static unsigned char intercom_send_default_cmd = 0x00;
static void intercom_standard_format_process(char buf[6], unsigned int receive_id, unsigned char cmd)
{
	memset(buf, 0, 6);
	buf[0] = CODE_START;
	buf[1] = OWNID;
	buf[2] = receive_id;
	buf[3] = cmd;
	buf[4] = (OWNID + receive_id + cmd) & 0xff;
	buf[5] = CODE_STOP;
}
/***
**   日期:2022-05-31 11:34:04
**   作者: leo.liu
**   函数作用：默认发送intercom事件函数
**   参数说明:
***/
static bool intercom_normal_send_default_event(unsigned int receive_id)
{
	char buf[6];
	intercom_standard_format_process(buf, receive_id, intercom_send_default_cmd);
	uart_write(intercom_uart_fd, buf, 6);
	return true;
}
static bool intercom_intercom_call_send_event(unsigned int receive_id)
{
	char buf[6];
	for (int i = 0; i < 4; i++)
	{
		unsigned char id = (0x01 << i) & receive_id;
		if (id)
		{
			intercom_standard_format_process(buf, i + 1, CMD_INTERPHONE_CALL);
			uart_write(intercom_uart_fd, buf, 6);
		}
	}
	return true;
}

static bool intercom_data_release_send_event(unsigned int receive_id)
{
	char buf[6];
	intercom_data_busy_enbale(false);
	Interphone_delay();
	intercom_standard_format_process(buf, receive_id, CMD_DATA_RELEASE);
	uart_write(intercom_uart_fd, buf, 6);

	/*************************************************************************
	 * @brief  使发送端也能接收到relase命令
	 * @date   2022-10-20 14:02
	 * @author xiaoele
	 **************************************************************************/
	intercom_data_release_receive_event(receive_id);
	return true;
}

static bool intercom_monitor_door_call_send_event(unsigned int receive_id)
{
	char buf[6];
	intercom_standard_format_process(buf, CODE_ALL_ID, monitor_valid_channel_check(MON_CH_CCTV1) == true ? CMD_CCTV1_SIGNAL_TRUE : CMD_CCTV1_SIGNAL_FALSE);
	uart_write(intercom_uart_fd, buf, 6);
	intercom_standard_format_process(buf, CODE_ALL_ID, monitor_valid_channel_check(MON_CH_CCTV2) == true ? CMD_CCTV2_SIGNAL_TRUE : CMD_CCTV2_SIGNAL_FALSE);
	uart_write(intercom_uart_fd, buf, 6);
	uart_write(intercom_uart_fd, buf, 6);

	intercom_standard_format_process(buf, receive_id, intercom_send_default_cmd);
	uart_write(intercom_uart_fd, buf, 6);
	return true;
}

static bool intercom_door_call_quit_event(unsigned int receive_id)
{
	char buf[6];
	Interphone_delay();
	intercom_standard_format_process(buf, receive_id, CMD_DOOR_CALL_QUIT);
	uart_write(intercom_uart_fd, buf, 6);
	return true;
}
static bool intercom_data_busy_send_event(unsigned int receive_id)
{
	char buf[6];
	intercom_busy_timer_start(1500);
	intercom_standard_format_process(buf, receive_id, CMD_DATA_BUSY_ACK);
	uart_write(intercom_uart_fd, buf, 6);
	return true;
}

static bool intercom_data_send_busy_unack_event(unsigned int receive_id)
{
	char buf[6];
	intercom_standard_format_process(buf, receive_id, intercom_send_default_cmd);
	uart_write(intercom_uart_fd, buf, 6);

	/*************************************************************************
	 * @brief  使发送端也能接收到unack命令
	 * @date   2022-10-20 14:02
	 * @author xiaoele
	 **************************************************************************/
	intercom_montior_busy_unack_receive_event(receive_id);
	return true;
}

static USER_INTERCOM_TM intercom_user_time;
static bool intercom_normal_send_time_set_event(unsigned int receive_id)
{
	char buf[6];
	intercom_standard_format_process(buf, receive_id, CMD_DATA_TIMESET);
	uart_write(intercom_uart_fd, buf, 6);
	uart_write(intercom_uart_fd, (char *)&intercom_user_time, sizeof(intercom_user_time));
	return true;
}

static const intercom_param_info intercom_send_handle[] = {
	{"CMD_INTERPHONE_CALL", CMD_INTERPHONE_CALL, intercom_intercom_call_send_event},
	{"CMD_INTERPHONE_JOIN", CMD_INTERPHONE_JOIN, intercom_normal_send_default_event},
	{"CMD_INTERPHONE_ANSWER", CMD_INTERPHONE_ANSWER, intercom_normal_send_default_event},
	{"CMD_DATA_BUSY", CMD_DATA_BUSY, intercom_normal_send_default_event},
	{"CMD_DATA_RELEASE", CMD_DATA_RELEASE, intercom_data_release_send_event},
	{"CMD_INTERPHONE_QUIT", CMD_INTERPHONE_QUIT, intercom_normal_send_default_event},
	{"CMD_DOOR_ENTER", CMD_DOOR_ENTER, intercom_normal_send_default_event},
	{"CMD_MONITOR_DOOR1", CMD_MONITOR_DOOR1, intercom_normal_send_default_event},
	{"CMD_MONITOR_DOOR2", CMD_MONITOR_DOOR2, intercom_normal_send_default_event},
	{"CMD_SWITCH_DOOR1", CMD_SWITCH_DOOR1, intercom_normal_send_default_event},
	{"CMD_SWITCH_DOOR2", CMD_SWITCH_DOOR2, intercom_normal_send_default_event},
	{"CMD_SWITCH_CCTV1", CMD_SWITCH_CCTV1, intercom_normal_send_default_event},
	{"CMD_SWITCH_CCTV2", CMD_SWITCH_CCTV2, intercom_normal_send_default_event},
	{"CMD_CCTV_ENTER", CMD_CCTV_ENTER, intercom_normal_send_default_event},
	{"CMD_MONITOR_CCTV1", CMD_MONITOR_CCTV1, intercom_normal_send_default_event},
	{"CMD_MONITOR_CCTV2", CMD_MONITOR_CCTV2, intercom_normal_send_default_event},
	{"CMD_DOORTOCCTV1", CMD_DOORTOCCTV1, intercom_normal_send_default_event},
	{"CMD_DOORTOCCTV2", CMD_DOORTOCCTV2, intercom_normal_send_default_event},
	{"CMD_CCTVTODOOR1", CMD_CCTVTODOOR1, intercom_normal_send_default_event},
	{"CMD_CCTVTODOOR2", CMD_CCTVTODOOR2, intercom_normal_send_default_event},
	{"CMD_CCTV1_SIGNAL_TRUE", CMD_CCTV1_SIGNAL_TRUE, intercom_normal_send_default_event},
	{"CMD_CCTV1_SIGNAL_FALSE", CMD_CCTV1_SIGNAL_FALSE, intercom_normal_send_default_event},
	{"CMD_CCTV2_SIGNAL_TRUE", CMD_CCTV2_SIGNAL_TRUE, intercom_normal_send_default_event},
	{"CMD_CCTV2_SIGNAL_FALSE", CMD_CCTV2_SIGNAL_FALSE, intercom_normal_send_default_event},
	{"CMD_DOOR1_CALL", CMD_DOOR1_CALL, intercom_monitor_door_call_send_event},
	{"CMD_DOOR2_CALL", CMD_DOOR2_CALL, intercom_monitor_door_call_send_event},
	{"CMD_DOOR_CALL_JOIN", CMD_DOOR_CALL_JOIN, intercom_normal_send_default_event},
	{"CMD_DOOR_CALL_QUIT", CMD_DOOR_CALL_QUIT, intercom_door_call_quit_event},
	{"CMD_INDOOR1_CALL", CMD_INDOOR1_CALL, intercom_normal_send_default_event},
	{"CMD_INDOOR2_CALL", CMD_INDOOR2_CALL, intercom_normal_send_default_event},
	{"CMD_INDOOR_CALL_ANSWER", CMD_INDOOR_CALL_ANSWER, intercom_normal_send_default_event},
	{"CMD_DOOR1_AUDIO", CMD_DOOR1_AUDIO, intercom_normal_send_default_event},
	{"CMD_DOOR2_AUDIO", CMD_DOOR2_AUDIO, intercom_normal_send_default_event},
	{"CMD_OPEN_DOOR1", CMD_OPEN_DOOR1, intercom_normal_send_default_event},
	{"CMD_OPEN_DOOR2", CMD_OPEN_DOOR2, intercom_normal_send_default_event},
	{"CMD_CLOSE_THE_DOOR", CMD_CLOSE_THE_DOOR, intercom_normal_send_default_event},

	{"CMD_DATA_REBOOT", CMD_DATA_REBOOT, intercom_normal_send_default_event},
	{"CMD_ALARM_SENSOR1", CMD_ALARM_SENSOR1, intercom_normal_send_default_event},
	{"CMD_ALARM_SENSOR2", CMD_ALARM_SENSOR2, intercom_normal_send_default_event},
	{"CMD_ALARM_QUIT", CMD_ALARM_QUIT, intercom_normal_send_default_event},
	{"CAM_ALARM_STOP", CAM_ALARM_STOP, intercom_normal_send_default_event},
	{"CMD_ALARM_SENSOR1_AGAIN", CMD_ALARM_SENSOR1_AGAIN, intercom_normal_send_default_event},
	{"CMD_ALARM_SENSOR2_AGAIN", CMD_ALARM_SENSOR2_AGAIN, intercom_normal_send_default_event},
	{"CMD_ALARM_RING_STOP", CMD_ALARM_RING_STOP, intercom_normal_send_default_event},
	{"CMD_DOOR_FASTMODE", CMD_DOOR_FASTMODE, intercom_normal_send_default_event},
	{"CMD_ALARM_GET_STATUS", CMD_ALARM_GET_STATUS, intercom_normal_send_default_event},

	{"CMD_DATA_BUSY_ACK", CMD_DATA_BUSY_ACK, intercom_data_busy_send_event},
	{"CMD_DATA_BUSY_UNACK", CMD_DATA_BUSY_UNACK, intercom_data_send_busy_unack_event},
	{"CMD_DATA_BUSY_NORMAL", CMD_DATA_BUSY_NORMAL, intercom_normal_send_default_event},

	{"CMD_DATA_TIMESET", CMD_DATA_TIMESET, intercom_normal_send_time_set_event},
};

/***
**   日期:2022-05-31 09:18:54
**   作者: leo.liu
**   函数作用：发送串口命令
**   参数说明:
***/
bool intercom_cmd_send(unsigned int receive_id, unsigned char cmd)
{
	int total = sizeof(intercom_send_handle) / sizeof(intercom_param_info);
	for (int i = 0; i < total; i++)
	{
		if ((cmd == intercom_send_handle[i].cmd) && (intercom_send_handle[i].handler != NULL))
		{
			printf("\033[1;34m"
				   "\n\rSend Event : ( id%d)  send  CMD -%s  to  ( id%d)\n\r"
				   "\033[0m",
				   OWNID, intercom_send_handle[i].str, receive_id);
			intercom_send_default_cmd = cmd;
			return intercom_send_handle[i].handler(receive_id);
		}
	}
	printf("\033[1;31m"
		   "intercom send:not find cmd event (%02x ->%d)\n\r"
		   "\033[0m",
		   cmd, receive_id);
	return false;
}
/***
**   日期:2022-06-01 09:57:30
**   作者: leo.liu
**   函数作用：发送cctv1的信号状态
**   参数说明:
***/
bool intercom_cctv_signale_state_send(unsigned int receive_id, MON_CH ch)
{
	if (OWNID != 1)
	{
		return false;
	}

	if (ch == MON_CH_CCTV1)
	{
		intercom_cmd_send(receive_id, monitor_valid_channel_check(MON_CH_CCTV1) == true ? CMD_CCTV1_SIGNAL_TRUE : CMD_CCTV1_SIGNAL_FALSE);
	}
	else if (ch == MON_CH_CCTV2)
	{
		intercom_cmd_send(receive_id, monitor_valid_channel_check(MON_CH_CCTV2) == true ? CMD_CCTV2_SIGNAL_TRUE : CMD_CCTV2_SIGNAL_FALSE);
	}

	return true;
}
/***
**   日期:2022-06-18 09:36:49
**   作者: leo.liu
**   函数作用：intercom时间同步
**   参数说明:
***/
bool intercom_user_time_sync_send(unsigned int receive_id, struct tm *tm)
{
	intercom_user_time.tm_year = tm->tm_year;
	intercom_user_time.tm_mon = tm->tm_mon;
	intercom_user_time.tm_mday = tm->tm_mday;
	intercom_user_time.tm_hour = tm->tm_hour;
	intercom_user_time.tm_min = tm->tm_min;
	intercom_user_time.tm_sec = tm->tm_sec;
	intercom_cmd_send(receive_id, CMD_DATA_TIMESET);
	return true;
}
