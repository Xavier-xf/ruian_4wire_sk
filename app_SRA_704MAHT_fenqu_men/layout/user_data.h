#ifndef _USER_DATA_H_
#define _USER_DATA_H_
#include <stdbool.h>
#include <time.h>
#include "tp9950.h"

#include "version.h"
#include "../../_wasApp/wasApp.h"





typedef struct
{
	bool enable;
	/***** 0:door1 ,1:door2 --- 3:cctv2 *****/
	char select_camera;
	/***** 0:photo 1:video *****/
	char saving_fmt;
	/***** 灵敏度 0：low,1:middle,2:height *****/
	char sensivity;
	/***** 定时器 *****/
	bool timer_en;
	/***** lcd *****/
	bool lcd_en;

	struct tm start;
	struct tm end;
} user_motion_info;

typedef struct
{
	bool key_sound;
	bool ring_mute;
	/***** 1-6 rings *****/
	int door1_tone;
	int door2_tone;
	int inter_tone;
	int ring_time;

	int door_ring_volume;
	int door_talk_volume;
	int inter_ring_volume;
	int inter_talk_volume;

} user_audio_info;

typedef struct
{
	int bright;
	int cont;
	int color;
} isp_info;

typedef struct
{
	/***** 0:lcd off 1:open frame *****/
	char standby_mode;
	/***** lcd的亮度 *****/
	int lcd_brigtness;

	/***** open frame time:0:always 1:时间段*****/
	char frame_time_en;
	/***** 转换为分钟 （hh：mm）*****/
	int frame_time_start;
	int frame_time_end;

	/***** 夜间模式 *****/
	bool night_mode;
	int night_time_start;
	int night_time_end;
	/***** 显示列表 0b 11111 低五位表示显示位*****/
	int frame_list;
	/***** 帧背景显示 *****/
	bool frame_background;

	isp_info door1;
	isp_info door2;
	isp_info cctv1;
	isp_info cctv2;

	int door1_fmt;
	int door2_fmt;
	int cctv1_fmt;
	int cctv2_fmt;
	int door1_fmt_records;
	int door2_fmt_records;
	int cctv1_fmt_records;
	int cctv2_fmt_records;
	
} user_display_info;

typedef struct
{
	/***** 0:english *****/
	char language;
	/***** 0：id1  1：id2 *****/
	char deive_id;

	unsigned char door_1_open_time;
	unsigned char door_2_open_time;


	/*****  password *****/
	char password[5];

} user_etc_info;

typedef struct
{
	
	bool auto_record;

	bool alarm_1_enable;
	bool alarm_1_trigger;

	bool alarm_2_enable;
	bool alarm_2_trigger;

} user_alarm_info;

typedef struct
{
	int upgrade_flag;			/* [0]-> 开机进入LOGO, [-1] 正在升级 [1] 升级完成 */
	char home_mode; 			/* [0]-> home 	[1]-> leave 	[2]-> sleep */
	char auto_record_mode;  	/* [0]-> off, 	[1]-> video, 	[2]-> photo */
	char always_record_choose; 	/* [0]-> OFF,  	[1]-> 10S, 		[2]-> 30S, [3]-> 60S*/
	bool wifi_enable;

	user_motion_info motion;

	user_audio_info audio;

	user_display_info display;

	user_etc_info etc;

	user_alarm_info alarm;

	bool reach_enable;   //hlf:已弃用
	char record_type;           /*0: video,  1: photo*/
	bool nobody_message;
	bool door1_reach_enable;
	bool door2_reach_enable;

} user_data_info;

bool user_data_save(void);
bool user_data_init(void);
user_data_info *user_data_get(void);
void user_data_reset(void);

#endif
