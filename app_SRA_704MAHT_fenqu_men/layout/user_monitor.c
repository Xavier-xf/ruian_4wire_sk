#include "user_monitor.h"
#include "user_gpio.h"
#include "gsm6502.h"
#include "tp9950.h"
#include "video_input.h"
#include "unistd.h"
#include "video_decode.h"
#include "user_intercom.h"
#include "layout_define.h"

#include "../share/include/lvgl/lv_task.h"

bool layout_monitor_report_vaild_channel(void);
/***
** 日期: 2022-05-12 15:17
** 作者: leo.liu
** 函数作用：监控状态
** 返回参数说明：
***/
static bool monitor_enable = false;
bool is_monior_enable(void)
{
	return monitor_enable;
}

static bool monitor_valid_ch[MON_CH_TOTAL] = {false};

static MON_CH montor_channel = MON_CH_NONE;
/***
** 日期: 2022-05-12 11:32
** 作者: leo.liu
** 函数作用：设置监控通道
** 返回参数说明：
***/
bool monitor_channel_set(MON_CH ch)
{
	montor_channel = ch;
	return true;
}

/***
** 日期: 2022-05-12 11:33
** 作者: leo.liu
** 函数作用：获取监控通道
** 返回参数说明：
***/
MON_CH monitor_channel_get(void)
{
	return montor_channel;
}


lv_task_t *monitor_exit_task = NULL;



/***
** 日期: 2022-05-12 11:17
** 作者: leo.liu
** 函数作用：打开户外机电源
** 返回参数说明：
***/
static void outdoor_power_enable(MON_CH ch, bool en)
{
	switch (ch)
	{
	case MON_CH_DOOR1:
		door1_power_enable(en);
		door2_power_enable(false);
		break;
	case MON_CH_DOOR2:
		door2_power_enable(en);
		door1_power_enable(false);
		break;
	default:
		door2_power_enable(false);
		door1_power_enable(false);
		break;
	}
}

/***
** 日期: 2022-05-12 11:23
** 作者: leo.liu
** 函数作用：开启模拟视频流向
** 返回参数说明：
** flg:0x01:only ch,0x02:obly inter, 0x03:ch and inter
***/
#define SWITCH_DATA_SET(data, flg, out1, out2, in) \
	data[out1][in] = (flg & 0x01) ? 1 : 0;     \
	data[out2][in] = (flg & 0x02) ? 1 : 0;

void video_switch_enable(MON_CH ch, char flg)
{
	unsigned char data[6][8] = {{0}, {0}};
	if (OWNID != 1)
	{
		SWITCH_DATA_SET(data, 0x03, OUT_BT601, OUT_INT_BT601, IN_IN1_DOOR);
	}
	else
	{
		if (ch == MON_CH_DOOR1)
		{
			SWITCH_DATA_SET(data, flg, OUT_BT601, OUT_INT_BT601, IN_DOOR1);
		}
		else if (ch == MON_CH_DOOR2)
		{
			SWITCH_DATA_SET(data, flg, OUT_BT601, OUT_INT_BT601, IN_DOOR2);
		}
		else if (ch == MON_CH_CCTV1)
		{
			SWITCH_DATA_SET(data, flg, OUT_BT601, OUT_INT_BT601, IN_CCTV1);
		}
		else if (ch == MON_CH_CCTV2)
		{
			SWITCH_DATA_SET(data, flg, OUT_BT601, OUT_INT_BT601, IN_CCTV2);
		}
		else if (ch == MON_CH_INTERCOM)
		{
			SWITCH_DATA_SET(data, flg, OUT_BT601, OUT_INT_BT601, IN_IN1_DOOR);
		}
	}
	gsm6502_open(data);
}
/***
**   日期:2022-06-01 17:21:28
**   作者: leo.liu
**   函数作用：关闭模拟视频通道
**   参数说明:
***/
void video_switch_disable(void)
{
	gsm6502_close();
} 

/***
** 日期: 2022-05-12 11:34
** 作者: leo.liu
** 函数作用：开启监控
** 返回参数说明：mask:0x01:indoor, 0x02:intercom ,0X03
***/
bool monitor_open(bool preview, unsigned char mask)
{
	if (montor_channel == MON_CH_NONE)
	{
		return false;
	}
	monitor_close();
	ak_sleep_ms(100);
	video_switch_enable(montor_channel, mask);
	
	if (OWNID == 1)
	{
		outdoor_power_enable(montor_channel, true);
	}
	if (mask & 0x01)
	{	
		video_display_preview_enable(preview);
		tp9950_vin1_enable(true);		LOG_WHITE("tp9950_vin1 enable(true)\n");
		tp9950_restart_det();
	}
	layout_monitor_report_vaild_channel();
	monitor_enable = true;
	return true;
}
/***
**   日期:2022-06-11 11:30:03
**   作者: leo.liu
**   函数作用：设置监控位置
**   参数说明:
***/
bool monitor_preivew_pos_set(int x, int y, int w, int h)
{
	return video_input_display_pos(x, y, w, h);
}

// static int door_close_reach_count = 0;
// static void monitor_monitor_close_reach_task(lv_task_t *task)
// {
// 	MON_CH ch = monitor_channel_get();
// 	++door_close_reach_count;
// 	if (door_close_reach_count == 1)
// 	{
// 		if (ch == MON_CH_DOOR1)
// 		{
// 			audio1_set_low_level();
// 		}
// 		else if (ch == MON_CH_DOOR2)
// 		{
// 			audio2_set_low_level();
// 		}
// 	}
// 	else if (door_close_reach_count == 2)
// 	{
// 		if (ch == MON_CH_DOOR1)
// 		{
// 			audio1_set_high_level();
// 		}
// 		else if (ch == MON_CH_DOOR2)
// 		{
// 			audio2_set_high_level();
// 		}
// 		door_close_reach_count = 0;
// 		lv_task_del(task);
// 	}
// }

/***
** 日期: 2022-05-12 11:36
** 作者: leo.liu
** 函数作用：关闭监控
** 返回参数说明：
***/
bool monitor_close(void)
{
	video_switch_disable();
	video_display_preview_enable(false);
	video_input_skip_frame_count_set(1000);
	
	tp9950_vin1_enable(false);		LOG_WHITE("tp9950_vin1 enable(false)\n");
	printf("hlf: montor_channel %d\n", montor_channel);
	outdoor_power_enable(montor_channel, false);
	monitor_enable = false;
	// lv_layout_task_create(monitor_monitor_close_reach_task, 100, LV_TASK_PRIO_MID, NULL);
	
	return true;
}

/***
** 日期: 2022-05-16 16:25
** 作者: leo.liu
** 函数作用：判断此通道时候有信号
** 返回参数说明：
***/
bool monitor_valid_channel_check(MON_CH channel)
{
	return monitor_valid_ch[channel];
}

/***
** 日期: 2022-05-16 16:38
** 作者: leo.liu
** 函数作用：设置通道有效
** 返回参数说明：
***/
void monitor_valid_channel_set(MON_CH ch, bool sate)
{
	monitor_valid_ch[ch] = sate;
}
