#ifndef _LAYOUT_DEFINE_H_
#define _LAYOUT_DEFINE_H_



#include <stdbool.h>
#include <stdio.h>
#include "lvgl/lvgl.h"
#include "lvgl/lv_img_decoder.h"
#include "rom.h"
#include "lv_msg_event.h"
#include "language.h"
#include "user_data.h"
#include "user_common.h"
#include "video_decode.h"
#include "user_standby.h"
#include "user_monitor.h"
#include "user_time.h"
#include "user_file.h"
#include "audio_input.h"
#include "layout_common.h"
#include "layout_setting_common.h"
#include "video_decode.h"
#include "user_monitor.h"
#include "tp9950.h"
#include "ringplay.h"
#include "tuya/tuya_api.h"
#include "video_encode.h"
#include "user_record.h"
#include "video_record.h"
#include "video_input.h"
#include "user_gpio.h"
#include "video_play.h"
#include "user_intercom.h"
#include "user_alarm_list.h"
#include "layout_setting_common.h"


#include "../../_wasApp/wasApp.h"

/* UI的主要颜色  土豪金  */
#define THEME_COLOR (0xC39A61)    //(0XDBB878)
#define COLOR_WHITE (0XFFFFFF)
#define COLOR_RED (0XE16E6E)

DEFINE_LAYOUT(logo);
DEFINE_LAYOUT(home);

DEFINE_LAYOUT(setting_record);
DEFINE_LAYOUT(setting_volume);
DEFINE_LAYOUT(setting_storage);
DEFINE_LAYOUT(setting_date_time);
DEFINE_LAYOUT(setting_display);
DEFINE_LAYOUT(setting_etc);
DEFINE_LAYOUT(setting_motion);
DEFINE_LAYOUT(setting_motion_timer);
DEFINE_LAYOUT(setting_volume_vol);
DEFINE_LAYOUT(setting_frame);
DEFINE_LAYOUT(setting_frame_time);
DEFINE_LAYOUT(setting_night_mode);
DEFINE_LAYOUT(setting_frame_list);
DEFINE_LAYOUT(setting_background);
DEFINE_LAYOUT(clear_screen);
DEFINE_LAYOUT(setting_language);
DEFINE_LAYOUT(setting_id);
DEFINE_LAYOUT(setting_password);
DEFINE_LAYOUT(system_info);

DEFINE_LAYOUT(calendar);

void setting_time_enter_flag_set(char);
DEFINE_LAYOUT(setting_time);

DEFINE_LAYOUT(close);
DEFINE_LAYOUT(frame_show);

DEFINE_LAYOUT(monitor);
DEFINE_LAYOUT(playback);
DEFINE_LAYOUT(playback_video);
DEFINE_LAYOUT(playback_photo);
DEFINE_LAYOUT(security);
DEFINE_LAYOUT(playback2);

DEFINE_LAYOUT(tuya);
DEFINE_LAYOUT(display2);
DEFINE_LAYOUT(transfer);

/***
**   日期:2022-05-28 14:56:15
**   作者: leo.liu
**   函数作用：标记进入触发是否时call机后进入，客户需求触发过的不需要再次记录
**   参数说明:
***/
void alarm_trigger_call_set(bool en);
/***
**   日期:2022-07-18 09:05:06
**   作者: leo.liu
**   函数作用：获取触发call机的警报状态
**   参数说明:
***/
bool alarm_trigger_call_get(void);
/***
**   日期:2022-05-31 15:24:51
**   作者: leo.liu
**   函数作用：检测是否需要警报触发
**   参数说明:
***/
bool alarm_trigger_check(void);
DEFINE_LAYOUT(alarm);
DEFINE_LAYOUT(intercom);
unsigned int layout_intercom_call_mask_get(void);
void layout_intercom_call_mask_set(unsigned int mask);
DEFINE_LAYOUT(intercom_out);
DEFINE_LAYOUT(intercom_in);
DEFINE_LAYOUT(intercom_talk);
DEFINE_LAYOUT(wifi_display);
DEFINE_LAYOUT(wifi_info);
void layout_wifi_input_set_user_name(const unsigned char *name);
void layout_wifi_input_mode_set(char mode);
DEFINE_LAYOUT(wifi_input);
DEFINE_LAYOUT(adj_display);
DEFINE_LAYOUT(alarm_list);

DEFINE_LAYOUT(always_record);
DEFINE_LAYOUT(system);
#endif