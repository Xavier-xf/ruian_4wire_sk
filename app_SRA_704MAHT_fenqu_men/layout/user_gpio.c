#include "user_gpio.h"
#include <stdio.h>
#include <pthread.h>
#include "user_time.h"
#include "lv_msg_event.h"
#include "user_data.h"
#include "user_monitor.h"
#include "user_intercom.h"
#include "user_common.h"
#include "layout_define.h"

// #define BL_PWM_CH 0
// #define BL_PWM_NO 2

#define WIFI_EN_GPIO_PIN 78
#define HOOK_CTRL_PIN 0
#define GATE_UNLOCK_PIN 9 // 13

#define DOOR1_CALL_PIN 42  // 33
#define CCTV1_POWER_PIN 37 // 34
#define AUDIO1_PWM_GPIO 24 // 38

#define CCTV2_POWER_PIN 38 // 40

#define TALK_OUTPUT_VOL_1_PIN 50
#define TALK_OUTPUT_VOL_2_PIN 51
#define RING_OUTPUT_VOL_2_PIN 48
#define RING_OUTPUT_VOL_1_PIN 49
#define POWER_AMPLIFIER_PIN 52 // 75
#define AUDIO_OUT_PIN 39
#define AUDIO_IN_PIN 71
#define AUDIO_DOOR2_PIN 70 // 79

#define AUDIO_DOOR1_PIN 69 // 80
#define MIC_SET_PIN 78	   // 81
#define VOICE_SET_PIN 27   // 82
// #define INTER_CONV_CNT_CTR_PIN 39
#define DOOR1_UNLOCK_PIN 7 // 87
#define DOOR2_UNLOCK_PIN 8 // 88
#define AUDIO2_PWM_GPIO 25 // 89

#define DOOR1_POWER_PIN 3			// 91
#define DOOR2_POWER_PIN 4			// 92
#define DOOR2_CALL_PIN 43			// 90
#define SENSOR1_DET_PIN 34			// 94
#define SENSOR2_DET_PIN 35			// 95
#define RE_AUDIO_MUTEX_PIN 78		// 96
#define RING_TO_OUTDOOR_MUTE_PIN 36 // 97
#define TP_RESET_GPIO_PIN 79		// 98

#if (PCB_DATE >= 230310)
/* 230310 是新贴的板子， 调整了部分IO口 */
#define _10INCH_SCL_PIN 78
#define _10INCH_SDA_PIN 78
#define IL34118_MIC_MUTE_PIN 29
#define IL34118_CD_PIN 28

#else

#define IL34118_MIC_MUTE_PIN 83
#define IL34118_CD_PIN 84

#endif

#define DOOR_CALL_DELAY 3000 /* 3s 内只能call一次 */
#define DOOR_CLOSE_CALL 3000 /* 设备关闭3s后才能重新call */

/*************************************************************************
 * @brief  hook 功能脚控制
 * @date   2023-03-08 11:05
 * @author xiaole
 * @param  level [GPIO_LEVEL_HIGH]/[GPIO_LEVEL_LOW]  设置高/低电平
 * @note   平时为高电平， 通话时拉底
 **************************************************************************/
bool hook_pin_level_set(GPIO_LEVEL level)
{
	return gpio_level_set(HOOK_CTRL_PIN, level);
}

/***
** 日期: 2022-04-28 10:08
** 作者: leo.liu
** 函数作用：功放控制IO
** 返回参数说明：
***/
bool power_amplifier_enable(bool en)
{
	return gpio_level_set(POWER_AMPLIFIER_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-04-28 10:19
** 作者: leo.liu
** 函数作用：铃声输出音量控制（0-3）
** 返回参数说明：
***/
bool ring_output_gpio_ctrl_volume(int vol)
{
	switch (vol)
	{
	case 0:
		LOG_WHITE("close volume\n");
		power_amplifier_enable(false);
	case 1:
		power_amplifier_enable(true);
		gpio_level_set(RING_OUTPUT_VOL_1_PIN, GPIO_LEVEL_HIGH);
		gpio_level_set(RING_OUTPUT_VOL_2_PIN, GPIO_LEVEL_HIGH);
		break;
	case 2:
		power_amplifier_enable(true);
		gpio_level_set(RING_OUTPUT_VOL_1_PIN, GPIO_LEVEL_HIGH);
		gpio_level_set(RING_OUTPUT_VOL_2_PIN, GPIO_LEVEL_LOW);
		break;
	case 3:
		power_amplifier_enable(true);
		gpio_level_set(RING_OUTPUT_VOL_1_PIN, GPIO_LEVEL_LOW);
		gpio_level_set(RING_OUTPUT_VOL_2_PIN, GPIO_LEVEL_HIGH);
		break;
	case 4:
		power_amplifier_enable(true);
		gpio_level_set(RING_OUTPUT_VOL_1_PIN, GPIO_LEVEL_LOW);
		gpio_level_set(RING_OUTPUT_VOL_2_PIN, GPIO_LEVEL_LOW);
		break;
	default:
		LOG_WHITE("ring output volume setting failed %d\n", vol);
		return false;
		break;
	}
	return true;
}

/***
** 日期: 2022-05-20 14:21
** 作者: leo.liu
** 函数作用：禁止itl34118 mic
** 返回参数说明：
***/
static void il34118_mic_mute_pin_ctrl(bool en)
{
	gpio_level_set(IL34118_MIC_MUTE_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-20 14:20
** 作者: leo.liu
** 函数作用：34118控制
** 返回参数说明：
***/
void il34118_enable_pin_ctrl(bool en)
{
	gpio_level_set(IL34118_CD_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-20 14:25
** 作者: leo.liu
** 函数作用：通话音量控制
** 返回参数说明：
***/
bool talk_output_gpio_ctrl_volume(int vol)
{
	switch (vol)
	{
	case 0:
		LOG_WHITE("volume level 0\n");
		il34118_enable_pin_ctrl(false);
		break;
	case 1:
		LOG_WHITE("volume level 1\n");
		il34118_enable_pin_ctrl(true);
		gpio_level_set(TALK_OUTPUT_VOL_1_PIN, GPIO_LEVEL_HIGH);
		gpio_level_set(TALK_OUTPUT_VOL_2_PIN, GPIO_LEVEL_HIGH);
		break;
	case 2:
		LOG_WHITE("volume level 2\n");
		il34118_enable_pin_ctrl(true);
		gpio_level_set(TALK_OUTPUT_VOL_1_PIN, GPIO_LEVEL_LOW);
		gpio_level_set(TALK_OUTPUT_VOL_2_PIN, GPIO_LEVEL_HIGH);
		break;
	case 3:
		LOG_WHITE("volume level 3\n");
		il34118_enable_pin_ctrl(true);
		gpio_level_set(TALK_OUTPUT_VOL_1_PIN, GPIO_LEVEL_HIGH);
		gpio_level_set(TALK_OUTPUT_VOL_2_PIN, GPIO_LEVEL_LOW);
		break;
	case 4:

		LOG_WHITE("volume level 4\n");
		il34118_enable_pin_ctrl(true);
		gpio_level_set(TALK_OUTPUT_VOL_1_PIN, GPIO_LEVEL_LOW);
		gpio_level_set(TALK_OUTPUT_VOL_2_PIN, GPIO_LEVEL_LOW);
		break;
	default:
		LOG_RED("talk output volume setting failed %d\n", vol);
		return false;
		break;
	}
	return true;
}

/***
** 日期: 2022-05-10 09:41
** 作者: leo.liu
** 函数作用：背光控制
** 返回参数说明：
***/
bool backlight_enable(bool en)
{
	// return pwm_enable(BL_PWM_NO, BL_PWM_CH, en);
	gpio_direction_set(82, GPIO_DIR_OUT);
	gpio_pull_enable(82, true);
	if (en)
		gpio_level_set(82, GPIO_LEVEL_HIGH);
	else
		gpio_level_set(82, GPIO_LEVEL_LOW);
	return true;
}

/***
** 日期: 2022-05-10 09:44
** 作者: leo.liu
** 函数作用：设置背光亮度
** 返回参数说明：
***/
// bool backlight_brightness_set(int per)
// {
// 	pwm_period_set(BL_PWM_NO, BL_PWM_CH, 65536);

// 	int duty = 5000 + per * (65536 - 5000) / 100;
// 	return pwm_duty_cycle_set(BL_PWM_NO, BL_PWM_CH, duty);
// }

/*************************************************************************
 * @brief  门口机关闭电源的时间错
 * @date   2022-12-20 14:50
 * @author xiaoele
 **************************************************************************/
static unsigned long long door1_close_ts = 0;
static unsigned long long door2_close_ts = 0;

/***
** 日期: 2022-05-12 11:04
** 作者: leo.liu
** 函数作用： door1 电源
** 返回参数说明：
***/
void door1_power_enable(bool en)
{
	if(user_data_get()->motion.enable  && user_data_get()->motion.select_camera == 0 && !en)//hlf
		return;
	if (en == false)
	{
		door1_close_ts = user_timestamp_us_get();
	}
	if ((cur_layout_get() == pLAYOUT(close) && user_data_get()->motion.enable  && user_data_get()->motion.select_camera == 0) || (user_data_get()->door1_reach_enable))
	{
		printf("hlf:333\n");
		gpio_level_set(DOOR1_POWER_PIN, GPIO_LEVEL_HIGH);
		return;
	}
	printf("hlf:444\n");
	gpio_level_set(DOOR1_POWER_PIN, en ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-12 11:04
** 作者: leo.liu
** 函数作用： door2 电源
** 返回参数说明：
***/
void door2_power_enable(bool en)
{
	if(user_data_get()->motion.enable  && user_data_get()->motion.select_camera == 1 && !en)//hlf
		return;
	if (en == false)
	{
		door2_close_ts = user_timestamp_us_get();
	}
	if ((cur_layout_get() == pLAYOUT(close) && user_data_get()->motion.enable && user_data_get()->motion.select_camera == 1) || (user_data_get()->door2_reach_enable))
	{
		printf("hlf:111\n");
		gpio_level_set(DOOR2_POWER_PIN, GPIO_LEVEL_HIGH);
		return;
	}
printf("hlf:222\n");
	gpio_level_set(DOOR2_POWER_PIN, en ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-12 09:43
** 作者: leo.liu
** 函数作用：IO电平变化检测
** 返回参数说明：
***/
extern bool key_sleep;
static void *gpio_det_task(void *arg)
{
	int gpio_group_pin[] = {DOOR1_CALL_PIN, DOOR2_CALL_PIN, SENSOR1_DET_PIN, SENSOR2_DET_PIN};
	GPIO_LEVEL gpio_group_level[] = {GPIO_LEVEL_LOW, GPIO_LEVEL_LOW, GPIO_LEVEL_LOW, GPIO_LEVEL_LOW};
	for (int i = 0; i < sizeof(gpio_group_pin) / sizeof(int); i++)
	{
		if (gpio_level_read(gpio_group_pin[i], &gpio_group_level[i]) == false)
		{
			LOG_RED("read gpio%d level failed \n", gpio_group_pin[i]);
		}
	}

	unsigned long long door1_call_ts = 0;
	unsigned long long door2_call_ts = 0;

	unsigned long long door_call_ts;
	GPIO_LEVEL level;

	usleep(1000 * 1000 * 2);
	printf("***** gpio detection task create sccess ! *****\n");

	while (1)
	{
		/*关闭背光后，call机检测延时1s，防止个别产品自动call机*/
		if(key_sleep)
		{
			key_sleep = false;
			sleep(1);
		}
		/***** door1 检测 *****/
		door_call_ts = user_timestamp_us_get();
		if ((gpio_level_read(gpio_group_pin[0], &level) == true) && (level != gpio_group_level[0]))
		{
			printf("/***** door1 检测 *****/\n");
			// ringplay_play_stop();
			gpio_group_level[0] = level;
			usleep(10 * 1000);
			GPIO_LEVEL lev;
			if (gpio_level_read(gpio_group_pin[0], &lev) == true && (lev == level))
			{
			if ((level == GPIO_LEVEL_LOW) && (abs(door_call_ts - door1_call_ts) > DOOR_CALL_DELAY) && (abs(door_call_ts - door1_close_ts) > DOOR_CLOSE_CALL))
			{
				door1_call_ts = user_timestamp_us_get();
				if (OWNID == 1)
				{
					printf("/***** door1 检测 *****/\n");
					lv_msg_send_cmd(MSG_EVENT_CMD_DOOR1_CALL, 0, 0);
				}
			}
			}
		}

		/***** door2 检测 *****/
		else if ((gpio_level_read(gpio_group_pin[1], &level) == true) && (level != gpio_group_level[1]))
		{
			gpio_group_level[1] = level;
			// ringplay_play_stop();
			usleep(10 * 1000);
			GPIO_LEVEL lev;
			if (gpio_level_read(gpio_group_pin[1], &lev) == true && (lev == level))
			{
			if ((level == GPIO_LEVEL_LOW) && (abs(door_call_ts - door2_call_ts) > DOOR_CALL_DELAY) && (abs(door_call_ts - door2_close_ts) > DOOR_CLOSE_CALL))
			{
				door2_call_ts = user_timestamp_us_get();
				if (OWNID == 1)
				{
					lv_msg_send_cmd(MSG_EVENT_CMD_DOOR2_CALL, 0, 0);
				}
			}
			}
		}

		if (user_data_get()->alarm.alarm_1_enable == true)
		{
			/***** sensor1 检测 *****/
			if ((gpio_level_read(gpio_group_pin[2], &level) == true) && (level != gpio_group_level[2]))
			{
				usleep(20 * 1000);
				if ((gpio_level_read(gpio_group_pin[2], &level) == true) && (level != gpio_group_level[2]))
				{
					gpio_group_level[2] = level;
					if ((level == GPIO_LEVEL_HIGH) && (user_data_get()->alarm.alarm_1_enable == true))
					{
						if (OWNID == 1)
						{
							lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR1_TRIGGER, 0, 0);
						}
					}
				}
			}
		}
		if (user_data_get()->alarm.alarm_2_enable == true)
		{
			/***** sensor2 检测 *****/
			if ((gpio_level_read(gpio_group_pin[3], &level) == true) && (level != gpio_group_level[3]))
			{
				usleep(20 * 1000);
				if ((gpio_level_read(gpio_group_pin[3], &level) == true) && (level != gpio_group_level[3]))
				{
					gpio_group_level[3] = level;
					if ((level == GPIO_LEVEL_HIGH) && (user_data_get()->alarm.alarm_2_enable == true))
					{
						if (OWNID == 1)
						{
							lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR2_TRIGGER, 0, 0);
						}
					}
				}
			}
		}
		usleep(10 * 1000);
	}
	return NULL;
}

/*************************************************************************
 * @brief  cctv1 电源控制
 * @date   2022-09-13 08:57
 * @author xiaoele
 **************************************************************************/
void cctv1_power_enable(bool en)
{
	if(user_data_get()->motion.enable  && user_data_get()->motion.select_camera == 2 && !en)//hlf
		return;
	gpio_level_set(CCTV1_POWER_PIN, en ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/*************************************************************************
 * @brief  cctv2 电源控制
 * @date   2022-09-13 08:57
 * @author xiaoele
 **************************************************************************/
void cctv2_power_enable(bool en)
{
	if(user_data_get()->motion.enable && user_data_get()->motion.select_camera == 3 && !en)//hlf
		return;
	gpio_level_set(CCTV2_POWER_PIN, en ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-12 11:07
** 作者: leo.liu
** 函数作用：tp9950复位
** 返回参数说明：
***/
void tp9950_pin_reset(void)
{
	gpio_level_set(TP_RESET_GPIO_PIN, GPIO_LEVEL_HIGH);
	usleep(1000 * 10);
	gpio_level_set(TP_RESET_GPIO_PIN, GPIO_LEVEL_LOW);
	usleep(1000 * 10);
	gpio_level_set(TP_RESET_GPIO_PIN, GPIO_LEVEL_HIGH);
	usleep(1000 * 10);
}

void tp9950_power_off(void)
{
	gpio_level_set(TP_RESET_GPIO_PIN, GPIO_LEVEL_LOW);
}
void tp9950_power_on(void)
{
	gpio_level_set(TP_RESET_GPIO_PIN, GPIO_LEVEL_HIGH);
}
bool tp9950_power_get(void)
{
	GPIO_LEVEL level;
	gpio_level_read(TP_RESET_GPIO_PIN, &level);
	return level == GPIO_LEVEL_LOW ? false : true;
}

/***
** 日期: 2022-05-20 14:05
** 作者: leo.liu
** 函数作用：控制铃声输出到户外机
** 返回参数说明：
***/
static void ring_to_outdoor_pin_ctrl(bool en)
{
	gpio_level_set(RING_TO_OUTDOOR_MUTE_PIN, en == true ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}

/***
** 日期: 2022-05-20 14:11
** 作者: leo.liu
** 函数作用：音频传输到door1
** 返回参数说明：
***/
void audio_to_outdoor1_pin_ctrl(bool en)
{
	gpio_level_set(AUDIO_DOOR1_PIN, en == true ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}
/***
** 日期: 2022-05-20 14:13
** 作者: leo.liu
** 函数作用：音频传输到door2
** 返回参数说明：
***/
void audio_to_outdoor2_pin_ctrl(bool en)
{
	gpio_level_set(AUDIO_DOOR2_PIN, en == true ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}

/***
** 日期: 2022-05-20 14:18
** 作者: leo.liu
** 函数作用：控制总线音频进入34118
** 返回参数说明：
***/
static void audio_to_il34118_pin_ctrl(bool en)
{
	gpio_level_set(AUDIO_IN_PIN, en == true ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}

/***
** 日期: 2022-05-20 17:09
** 作者: leo.liu
** 函数作用：控制总线音频输出到下一台设备
** 返回参数说明：
***/
static void audio_to_inter_pin_ctrl(bool en)
{
	gpio_level_set(AUDIO_OUT_PIN, en == true ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}

/***
** 日期: 2022-05-20 14:27
** 作者: leo.liu
** 函数作用：通话增益控制
** 返回参数说明：通话的时候拉高，其余都拉低
***/
// static void talk_agin_pin_ctrl(bool en)
// {
// 	gpio_level_set(INTER_CONV_CNT_CTR_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
// }

/***
** 日期: 2022-05-20 14:29
** 作者: leo.liu
** 函数作用：door1常规锁控制
** 返回参数说明：
***/
static void door1_unlock_pin_ctrl(bool en)
{
	gpio_level_set(DOOR1_UNLOCK_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-20 14:33
** 作者: leo.liu
** 函数作用：door2锁
** 返回参数说明:
***/
static void door2_unlock_pin_ctrl(bool en)
{
	gpio_level_set(DOOR2_UNLOCK_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

void gate_unlock_pin_ctrl(bool en)
{
	gpio_level_set(GATE_UNLOCK_PIN, en == true ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

/***
** 日期: 2022-05-21 11:03
** 作者: leo.liu
** 函数作用：选择tuya/indoor spk
** 返回参数说明：
***/
void tuya_spk_sw_pin_enable(bool en)
{
	gpio_level_set(VOICE_SET_PIN, en == false ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}
/***
** 日期: 2022-05-21 11:03
** 作者: leo.liu
** 函数作用：选择tuya/indoor mic
** 返回参数说明：
***/
void tuya_mic_sw_pin_enable(bool en)
{
	gpio_level_set(MIC_SET_PIN, en == false ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}

/***
**   日期:2022-05-23 09:39:26
**   作者: leo.liu
**   函数作用：记录声音
**   参数说明:
***/
void voice_record_pin_enable(bool en)
{
	gpio_level_set(RE_AUDIO_MUTEX_PIN, en == true ? GPIO_LEVEL_LOW : GPIO_LEVEL_HIGH);
}

#if 0
/*************************************************************************
 * @brief  wifi en 引脚电平控制
 * @date   2023-01-06 11:20
 * @author xiaole
 **************************************************************************/
void wifi_en_pin_enable(bool en)
{
	LOG_YELLOW("wifi en :%s\n", en ? "true":"false");
	gpio_level_set(WIFI_EN_GPIO_PIN, en ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}
#endif

// void audio1_set_high_level()
// {
// 	gpio_level_set(AUDIO1_PWM_GPIO, GPIO_LEVEL_HIGH);
// }

// void audio1_set_low_level()
// {
// 	gpio_level_set(AUDIO1_PWM_GPIO, GPIO_LEVEL_LOW);
// }

// void audio2_set_high_level()
// {
// 	gpio_level_set(AUDIO2_PWM_GPIO, GPIO_LEVEL_HIGH);
// }

// void audio2_set_low_level()
// {
// 	gpio_level_set(AUDIO2_PWM_GPIO, GPIO_LEVEL_LOW);
// }

/***
** 日期: 2022-04-28 10:11
** 作者: leo.liu
** 函数作用：应用层对GPIO进行初始化
** 返回参数说明：
***/
void layout_gpio_init(void)
{
	gpio_direction_set(GATE_UNLOCK_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(GATE_UNLOCK_PIN, true);
	gpio_level_set(GATE_UNLOCK_PIN, GPIO_LEVEL_LOW);

	gpio_direction_set(AUDIO1_PWM_GPIO, GPIO_DIR_OUT);
	gpio_pull_enable(AUDIO1_PWM_GPIO, true);
	gpio_level_set(AUDIO1_PWM_GPIO, GPIO_LEVEL_LOW);

	gpio_direction_set(AUDIO2_PWM_GPIO, GPIO_DIR_OUT);
	gpio_pull_enable(AUDIO2_PWM_GPIO, true);
	gpio_level_set(AUDIO2_PWM_GPIO, GPIO_LEVEL_LOW);

	gpio_direction_set(HOOK_CTRL_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(HOOK_CTRL_PIN, true);
	hook_pin_level_set(GPIO_LEVEL_HIGH);

	/***** 功放IO初始化 *****/
	gpio_direction_set(POWER_AMPLIFIER_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(POWER_AMPLIFIER_PIN, true);
	power_amplifier_enable(false);

	/***** 铃声音量控制 *****/
	gpio_direction_set(RING_OUTPUT_VOL_1_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(RING_OUTPUT_VOL_1_PIN, true);

	gpio_direction_set(RING_OUTPUT_VOL_2_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(RING_OUTPUT_VOL_2_PIN, true);
	ring_output_gpio_ctrl_volume(3);

	/***** 通话音量 *****/
	gpio_direction_set(TALK_OUTPUT_VOL_1_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(TALK_OUTPUT_VOL_1_PIN, true);

	gpio_direction_set(TALK_OUTPUT_VOL_2_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(TALK_OUTPUT_VOL_2_PIN, true);
	talk_output_gpio_ctrl_volume(0);

	/***** 初始化背光 *****/
	// pwm_init(BL_PWM_NO, BL_PWM_CH);

	/***** 检测GPIO初始化 *****/
	gpio_direction_set(DOOR1_CALL_PIN, GPIO_DIR_IN);
	gpio_direction_set(DOOR2_CALL_PIN, GPIO_DIR_IN);
	gpio_direction_set(SENSOR1_DET_PIN, GPIO_DIR_IN);
	gpio_direction_set(SENSOR2_DET_PIN, GPIO_DIR_IN);

	/***** 初始化户外机电源 *****/
	gpio_direction_set(DOOR1_POWER_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(DOOR1_POWER_PIN, true);
	gpio_direction_set(DOOR2_POWER_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(DOOR2_POWER_PIN, true);
	gpio_direction_set(CCTV1_POWER_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(CCTV1_POWER_PIN, true);
	gpio_direction_set(CCTV2_POWER_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(CCTV2_POWER_PIN, true);
	door1_power_enable(false);
	door2_power_enable(false);
	cctv1_power_enable(true);
	cctv2_power_enable(true);

	/***** 初始化tp9950复位 *****/
	gpio_direction_set(TP_RESET_GPIO_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(TP_RESET_GPIO_PIN, true);

	/***** 铃声输出到户外机 *****/
	gpio_direction_set(RING_TO_OUTDOOR_MUTE_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(RING_TO_OUTDOOR_MUTE_PIN, true);
	ring_to_outdoor_pin_ctrl(false);

	/***** 声音传输到门口机1 *****/
	gpio_direction_set(AUDIO_DOOR1_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(AUDIO_DOOR1_PIN, true);
	audio_to_outdoor1_pin_ctrl(false);

	/***** 声音传输到门口机2 *****/
	gpio_direction_set(AUDIO_DOOR2_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(AUDIO_DOOR2_PIN, true);
	audio_to_outdoor2_pin_ctrl(false);

	/***** 使能34118 *****/
	gpio_direction_set(IL34118_CD_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(IL34118_CD_PIN, true);
	il34118_enable_pin_ctrl(false);

	/***** 禁止il34118 mic *****/
	gpio_direction_set(IL34118_MIC_MUTE_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(IL34118_MIC_MUTE_PIN, true);
	il34118_mic_mute_pin_ctrl(true);

	/***** 通话il34118增益控制 *****/
	// gpio_direction_set(INTER_CONV_CNT_CTR_PIN, GPIO_DIR_OUT);
	// gpio_pull_enable(INTER_CONV_CNT_CTR_PIN, true);
	// talk_agin_pin_ctrl(false);

	/***** door1-unlock *****/
	gpio_direction_set(DOOR1_UNLOCK_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(DOOR1_UNLOCK_PIN, true);
	door1_unlock_pin_ctrl(false);

	/***** door2-unlock *****/
	gpio_direction_set(DOOR2_UNLOCK_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(DOOR2_UNLOCK_PIN, true);
	door2_unlock_pin_ctrl(false);

	/***** 音频输入pin *****/
	gpio_direction_set(AUDIO_IN_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(AUDIO_IN_PIN, true);
	audio_to_il34118_pin_ctrl(false);

	/***** 音频输出pin *****/
	gpio_direction_set(AUDIO_OUT_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(AUDIO_OUT_PIN, true);
	audio_to_inter_pin_ctrl(false);

	/***** tuya spk *****/
	gpio_direction_set(VOICE_SET_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(VOICE_SET_PIN, true);
	tuya_spk_sw_pin_enable(false);

	/***** tuya spk *****/
	gpio_direction_set(MIC_SET_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(MIC_SET_PIN, true);
	tuya_mic_sw_pin_enable(false);

	/*****  声音记录 *****/
	gpio_direction_set(RE_AUDIO_MUTEX_PIN, GPIO_DIR_OUT);
	gpio_pull_enable(RE_AUDIO_MUTEX_PIN, true);
	voice_record_pin_enable(false);

	/* if (OWNID == 1) */
	{
		pthread_t thread_t;
		pthread_create(&thread_t, user_pthread_atter_get(), gpio_det_task, NULL);
	}
}

/***
** 日期: 2022-05-20 17:03
** 作者: leo.liu
** 函数作用：通话打开
** 返回参数说明：
***/
bool door_audio_talk(AUDIO_CH ch)
{
	switch (ch)
	{
	case AUDIO_CH_DOOR1:
		audio_to_outdoor1_pin_ctrl(true);
		audio_to_inter_pin_ctrl(true);
		audio_to_il34118_pin_ctrl(true);
		il34118_enable_pin_ctrl(true);
		il34118_mic_mute_pin_ctrl(false);
		power_amplifier_enable(true);
		talk_output_gpio_ctrl_volume(user_data_get()->audio.door_talk_volume);

		audio_to_outdoor2_pin_ctrl(false);
		// talk_agin_pin_ctrl(false);
		break;
	case AUDIO_CH_DOOR2:
		audio_to_outdoor2_pin_ctrl(true);
		audio_to_inter_pin_ctrl(true);
		audio_to_il34118_pin_ctrl(true);
		il34118_enable_pin_ctrl(true);
		il34118_mic_mute_pin_ctrl(false);
		power_amplifier_enable(true);
		talk_output_gpio_ctrl_volume(user_data_get()->audio.door_talk_volume);

		audio_to_outdoor1_pin_ctrl(false);
		// talk_agin_pin_ctrl(false);
		break;
	case AUDIO_CH_INTER:
		audio_to_inter_pin_ctrl(true);
		audio_to_il34118_pin_ctrl(true);
		il34118_enable_pin_ctrl(true);
		il34118_mic_mute_pin_ctrl(false);
		power_amplifier_enable(true);
		talk_output_gpio_ctrl_volume(user_data_get()->audio.inter_talk_volume);
		audio_to_outdoor1_pin_ctrl(false);
		audio_to_outdoor2_pin_ctrl(false);
		
		// talk_agin_pin_ctrl(true);
		break;
	case AUDIO_CH_CLOSE:
	default:
		talk_output_gpio_ctrl_volume(0);
		power_amplifier_enable(false);

		il34118_mic_mute_pin_ctrl(true);
		il34118_enable_pin_ctrl(false);
		audio_to_il34118_pin_ctrl(false);
		audio_to_outdoor1_pin_ctrl(false);
		audio_to_outdoor2_pin_ctrl(false);
		audio_to_inter_pin_ctrl(false);
		// talk_agin_pin_ctrl(true);

		break;
	}

	/* Hook 版本 */

	switch (ch)
	{
	case AUDIO_CH_DOOR1:
	case AUDIO_CH_DOOR2:
	case AUDIO_CH_INTER:
		hook_pin_level_set(GPIO_LEVEL_LOW);

		break;

	case AUDIO_CH_CLOSE:
	default:
		hook_pin_level_set(GPIO_LEVEL_HIGH);
		break;
	}

	return true;
}

/***
** 日期: 2022-05-21 09:07
** 作者: leo.liu
** 函数作用：铃声输出到户外机控制
** 返回参数说明：
***/
bool call_ring_to_outdoor_ctrl(AUDIO_CH ch, bool en)
{

	power_amplifier_enable(en);
	ring_to_outdoor_pin_ctrl(en);
	audio_to_il34118_pin_ctrl(en);
	switch (ch)
	{
	case AUDIO_CH_DOOR1:
		audio_to_outdoor1_pin_ctrl(true);
		audio_to_outdoor2_pin_ctrl(false);
		audio_to_inter_pin_ctrl(true);
		break;
	case AUDIO_CH_DOOR2:
		audio_to_outdoor1_pin_ctrl(false);
		audio_to_outdoor2_pin_ctrl(true);
		audio_to_inter_pin_ctrl(true);
		break;
	case AUDIO_CH_CLOSE:
		audio_to_outdoor1_pin_ctrl(false);
		audio_to_outdoor2_pin_ctrl(false);
		audio_to_inter_pin_ctrl(false);
		break;
	default:
		break;
	}
	return true;
}

/*************************************************************************
 * @brief  开/关锁处理
 * @date   2022-10-09 11:45
 * @author xiaoele
 **************************************************************************/
void lock_state_ctrl(MON_CH ch, bool en)
{

	if (ch == MON_CH_DOOR1)
	{
		door1_unlock_pin_ctrl(en);
	}
	else if (ch == MON_CH_DOOR2)
	{
		door2_unlock_pin_ctrl(en);
	}
}

/***
** 日期: 2022-05-21 09:01
** 作者: leo.liu
** 函数作用：关锁
** 返回参数说明：
***/
void monitor_unlcok_close(void)
{

	door1_unlock_pin_ctrl(false);
	door2_unlock_pin_ctrl(false);

	if (OWNID != 1)
	{
		intercom_cmd_send(1, CMD_CLOSE_THE_DOOR);
	}
}

/***
**   日期:2022-05-23 09:31:58
**   作者: leo.liu
**   函数作用：打开声音录制
**   参数说明:
***/
void monitor_record_pin_enable(bool en)
{
	voice_record_pin_enable(en);
	if (en == false)
	{
		return;
	}
	MON_CH ch = monitor_channel_get();
	if (ch == MON_CH_DOOR1)
	{
		audio_to_outdoor1_pin_ctrl(true);
	}
	else if (ch == MON_CH_DOOR2)
	{
		audio_to_outdoor2_pin_ctrl(true);
	}
	audio_to_inter_pin_ctrl(true);
	audio_to_il34118_pin_ctrl(true);
}

/***
**   日期:2022-05-26 16:47:55
**   作者: leo.liu
**   函数作用：判断sensor1电平是否正常
**   参数说明:
***/
bool sercurity_sensor1_normal_check(void)
{
	GPIO_LEVEL level;
	if (gpio_level_read(SENSOR1_DET_PIN, &level) == false)
	{
		return false;
	}
	return level == GPIO_LEVEL_LOW ? true : false;
}
/***
**   日期:2022-05-26 16:47:55
**   作者: leo.liu
**   函数作用：判断sensor2电平是否正常
**   参数说明:
***/
bool sercurity_sensor2_normal_check(void)
{
	GPIO_LEVEL level;
	if (gpio_level_read(SENSOR2_DET_PIN, &level) == false)
	{
		return false;
	}
	return level == GPIO_LEVEL_LOW ? true : false;
}
/***
**   日期:2022-06-01 10:34:59
**   作者: leo.liu
**   函数作用：开启intercom音频流
**   参数说明:
***/
bool intercom_audio_enable(AUDIO_CH ch)
{
	audio_to_inter_pin_ctrl(true);
	if (ch == AUDIO_CH_DOOR1)
	{
		audio_to_outdoor1_pin_ctrl(true);
	}
	else if (ch == AUDIO_CH_DOOR2)
	{
		audio_to_outdoor2_pin_ctrl(true);
	}

	return true;
}

/*************************************************************************
 * @brief  涂鸦通话/监控时,需要关闭io
 * @date   2022-10-27 11:49
 * @author xiaoele
 **************************************************************************/
void tuya_talk_gpio_ctrl(void)
{
	power_amplifier_enable(false);
	il34118_mic_mute_pin_ctrl(false);
	il34118_enable_pin_ctrl(false);
	ring_to_outdoor_pin_ctrl(false);

	talk_output_gpio_ctrl_volume(user_data_get()->audio.door_talk_volume);
}