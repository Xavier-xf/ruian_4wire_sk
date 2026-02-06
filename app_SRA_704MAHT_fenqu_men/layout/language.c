#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "language.h"

#include "../../_wasApp/wasApp.h"

/***
**   日期:2022-07-07 10:36:31
**   作者: leo.liu
**   函数作用：其他没有显示的字体
**   参数说明:
***/
static LANGUAGE_ID language_cur_id = LANGUAGE_ID_CHINESE;

/***
** 日期: 2022-04-26 08:55
** 作者: leo.liu
** 函数作用：设置当前语言
** 返回参数说明：
***/
void language_id_set(LANGUAGE_ID id)
{
	language_cur_id = id;
}

/***
** 日期: 2022-04-26 08:56
** 作者: leo.liu
** 函数作用：获取当前语言ID
** 返回参数说明：
***/
LANGUAGE_ID language_id_get(void)
{
	return language_cur_id;
}

static const char *language_default_group[LANGUAGE_STRING_TOTAL] =
{
	"English",
	"OFF",
	"ON",
	"Video",
	"Photo",
	"Cancel",
	"Confirm",
	"Door1",
	"Door2",
	"CCTV1",
	"CCTV2",
	"Monitor",
	"CCTV",
	"Intercom",
	"PlayBack",
	"Unlock",
	"At Home",
	"Leave Home",
	"DND",
	"Mon",
	"Tue",
	"Wed",
	"Thu",
	"Fri",
	"Sat",
	"Sun",
	"January",
	"February",
	"March",
	"April",
	"May",
	"June",
	"July",
	"August",
	"September",
	"October",
	"November",
	"December",
	"Using by App",
	"Configuration",
	"Recording",
	"Volume",
	"Storage",
	"Time",
	"Display",
	"Others",
	"Auto Recording",
	"Motion Detection",
	"Wi-Fi",
	"Always monitoring",
	"10 Seconds",
	"30 Seconds",
	"60 Seconds",
	"Key Tone",
	"Door1 Ring",
	"Door2 Ring",
	"Intercom Ring",
	"Ring1",
	"Ring2",
	"Ring3",
	"Ring4",
	"Ring5",
	"Ring6",
	"Format SD card",
	"Delete Option",
	"Formatting Sd Card...",
	"Delete File...",
	"Screen Adjustment",
	"Standby Mode",
	"Cleaning Mode",
	"Display",
	"LCD OFF(After 30sec)",
	"Lock screen wallpaper",
	"End Time",
	"Door 1 Format Setting",
	"Door 2 Format Setting",
	"CCTV 1 Format Setting",
	"CCTV 2 Format Setting",
	"System Time",
	"Sync time",
	"Language",
	"Extension ID",
	"Door 1 Unlock Time",
	"Door 2 Unlock Time",
	"Security Password",
	"System Reset",
	"Version",
	"Room 1",
	"Room 2",
	"Room 3",
	"Room 4",
	"Restore Defaults?",
	"Delete uuid?",
	"Active Motion Detection",
	"Camera Select",
	"Storage Mode",
	"High",
	"Middle",
	"Low",
	"Sensitivity",
	"Motion Timer",
	"Lcd active for Motion Detection",
	"Active Motion Timers",
	"Screen lock time",
	"Night Mode",
	"Wallpaper List",
	"Wallpaper",
	"Loop Playback",
	"No Background Image",
	"Basic wallpaper",
	"Not Available in Motion Detection Mode",
	"Time",
	"Start",
	"End",
	"Time",
	"Calendar",
	"PlayBack",
	"Door1 & CCTV 1",
	"Door2 & CCTV 2",
	"Password Error",
	"Apply",
	"Enter Password",
	"Password Reset",
	"New Password",
	"Confirm Password",
	"Delete the Photo?",
	"Delete the Video?",
	"Sercurity",
	"Auto Rec",
	"Security Sensor 1",
	"Security Sensor 2",
	"Security function is running",
	"End",
	"Execution",
	"Security 1 sensor status",
	"Security 2 sensor status",
	"Check Security 1, 2 sensor status",
	"Security Emergency",
	"Security Sensor 1 Emergency",
	"Security Sensor 2 Emergency",
	"Emergency Records",
	"Connecting…",
	"On the line",
	"Wi-Fi",
	"Connected Network",
	"Searched Network",
	"Encryption method",
	"IP Address",
	"Add Wi-Fi Network",
	"Please enter the account number",
	"connecting",
	"Network Error. Please check the internet network.",
	"Switch",
	"Photo",
	"Recoed",
	"Answer",
	"Unlock",
	"Back",
	"SD card not found",
	"connection succeeded",
	"CCTV not found",
	"Monitor not found",
	"ID Error",
	"Please check sensor 1",
	"Please check sensor 2",
	"Please check sensor state",
	"Sensor not selected",
	"Device busy",
	"No answer",
	"Other devices not found!",
	"Password is too simple",
	"Password Error",
	"No signal from any device",
	"Ring Volume",
	"Call Volume",
	"Intercom Ring Volume",
	"Intercom Call Volume",
	"System",
	"Release Date",
	"SD Remain Space",
	"Ring Time",
	"Door Power",
	"Delete All?",
	"Setting",//hlf
	"Home mode",
	"Record type",
	"hang up",
	"Scene mode",
	"Tip:The start time cannot be greater than the end time",
	"Screen resolution",
	"Nobody at home reminder",
	"Door1 Power",
	"Door2 Power"
	"Brightness",           // LAN_BRIGHTNESS
    "Chroma",     // LAN_COLOR_SATURATION
    "Contrast"              // LAN_CONTRAST
};




/*************************************************************************
 * @brief  获取指定语言 对应的字符
 * @date   2023-02-13 08:16
 * @author xiaole
 **************************************************************************/
const char *language_str_get_by_lan(LANGUAGE_STRING_INDEX index, LANGUAGE_ID language)
{
	if (is_language_xls_inited())
	{
		/* 初始化成功， 获取表格的字符 */
		return lang_xls_str_get(index, language);
	}
	else
	{
		/* 初始化失败， 获取默认字符 */
		return language_default_group[index];
	}
}


/*************************************************************************
 * @brief  获取表格里面的文字
 * @date   2023-02-13 08:14
 * @author xiaole
 **************************************************************************/
const char *lang_str_get(LANGUAGE_STRING_INDEX index)
{
	if (is_language_xls_inited())
	{
		/* 初始化成功， 获取表格的字符 */
		return lang_xls_str_get(index, language_cur_id);
		
	}
	else
	{
		/* 初始化失败， 获取默认字符 */
		return language_default_group[index];
	}
}



