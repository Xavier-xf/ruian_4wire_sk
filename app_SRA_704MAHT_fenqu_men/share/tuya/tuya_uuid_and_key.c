#include "tuya_uuid_and_key.h"
#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/dir.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include "user_common.h"
#include "user_file.h"
#include "xls.h"




/*****  文件名格式为”xxxx-xx-xx.xls“ *****/
#define SD_TUYA_XLS_PATH 	SD_BASE_PATH		"/tuya_key"
#define BURN_CONFIG_PATH	SD_TUYA_XLS_PATH 	"/burn_config.txt"
#define BURN_INI_PATH		SD_TUYA_XLS_PATH	"/burn.ini"


static char tuya_uuid_and_key_find_file[128] = {0};		/*****  tuya配置文档的文件名 *****/
static bool is_tuya_uuid_and_kay_register = false;		/*****  标志tuya id已经注册 *****/


extern void msg_toast(const char *str, short int type, int repeat, int offset);

static int tuya_uid_auto_burn_state = 0;				/* [-1]->自动烧录失败 [0]->不自动烧录  [1]->自动烧录成功 */
int tuya_uid_auto_burn_state_get(void)
{
	return tuya_uid_auto_burn_state;
}

void tuya_uid_auto_burn_state_set(int flg)
{
	tuya_uid_auto_burn_state = flg;
}

/***
**   日期:2022-05-27 08:19:56
**   作者: leo.liu
**   函数作用：判断tuya密钥是否存在
**   参数说明:
***/
static bool tuya_uuid_and_key_exist_check(void)
{
	struct dirent *pdirent;
	struct tm tm;
	int find_count = 0;
	int index = 0;
	is_tuya_uuid_and_kay_register = false;
	memset(tuya_uuid_and_key_find_file, 0, sizeof(tuya_uuid_and_key_find_file));

	DIR *d_info = opendir(TUYA_UUID_AND_KEY_CONF_PATH);
	if (d_info)
	{
		while ((pdirent = readdir(d_info)) != NULL)
		{
			if ((pdirent->d_type & DT_REG) && (strstr(pdirent->d_name, ".conf")) && (strlen(pdirent->d_name) == 21))
			{
				LOG_WHITE("find %s\n", pdirent->d_name);
				sscanf(pdirent->d_name, "%04d-%02d-%02d-%05d.conf", &tm.tm_year, &tm.tm_mon, &tm.tm_mday, &index);
				if ((tm.tm_year > 2021) && (tm.tm_year < 2099) && (tm.tm_mon > 0) && (tm.tm_mon < 13) && (tm.tm_mday > 0) && (tm.tm_mday < 32))
				{
					sprintf(tuya_uuid_and_key_find_file, "%s", pdirent->d_name);
					find_count++;
					break;
				}
			}
		}
		closedir(d_info);
	}

	bool reslut = false;
	if (find_count > 0)
	{
		is_tuya_uuid_and_kay_register = true;
		reslut = true;
	}
	return reslut;
}

/***
**   日期:2022-05-27 08:13:17
**   作者: leo.liu
**   函数作用：遍历文件是否存在
**   参数说明:
**   2022-12-02.xls  [O]
**   2022-12-2.xls   [X]
***/
static bool tuya_key_xls_exist_check(void)
{
	if (is_tuya_uuid_and_kay_register == true)
	{
		return true;
	}
	struct tm tm;
	struct dirent *pdirent;
	int find_count = 0;

	mount_sdcard_func();
	
	DIR *d_info = opendir(SD_TUYA_XLS_PATH);
	if (d_info)
	{
		while ((pdirent = readdir(d_info)) != NULL)
		{
			LOG_WHITE("cur file:%s\n", pdirent->d_name);

			if ((pdirent->d_type & DT_REG) && (strstr(pdirent->d_name, ".xls")) && (strlen(pdirent->d_name) == 14))
			{
				sscanf(pdirent->d_name, "%04d-%02d-%02d.xls", &tm.tm_year, &tm.tm_mon, &tm.tm_mday);
				if ((tm.tm_year > 2021) && (tm.tm_year < 2099) && (tm.tm_mon > 0) && (tm.tm_mon < 13) && (tm.tm_mday > 0) && (tm.tm_mday < 32))
				{
					find_count++;
				}
			}
		}
		closedir(d_info);
	}

	bool reslut = false;
	if (find_count == 1)
	{
		reslut = true;
		memset(tuya_uuid_and_key_find_file, 0, sizeof(tuya_uuid_and_key_find_file));
		sprintf(tuya_uuid_and_key_find_file, "%04d-%02d-%02d.xls", tm.tm_year, tm.tm_mon, tm.tm_mday);
		LOG_WHITE("find tuya xls %s/%s \n", SD_TUYA_XLS_PATH, tuya_uuid_and_key_find_file);
	}
	return reslut;
}





/***
**   日期:2022-05-27 16:10:13
**   作者: leo.liu
**   函数作用：判断头文件是否满足格式
**   参数说明:
***/
static bool tuya_xls_head_valid_check(const xlsWorkSheet *sheet)
{
	LOG_WHITE("lastcol = %d \n", sheet->rows.lastcol);
	if (sheet->rows.lastcol < 1)
	{
		return false;
	}

	struct st_row_data *row = &sheet->rows.row[0];

	unsigned char *row_str = row->cells.cell[0].str;
	LOG_WHITE(" row->cells.cell[0].str:[%s] \n",row_str);
	if ((strcmp((char *)row_str, "uuid") != 0) && (strcmp((char *)row_str, "UUID") != 0))
	{
		msg_toast((const char *)row_str, 2, 10, -1);
		return false;
	}
	
	row_str = row->cells.cell[1].str;
	LOG_WHITE(" row->cells.cell[1].str:[%s] \n",row_str);
	if ((strcmp((char *)row_str, "key") != 0) && (strcmp((char *)row_str, "KEY") != 0))
	{
		msg_toast((const char *)row_str, 2, 10, -1);
		return false;
	}

	return true;
}

static bool tuya_conf_uuid_key_save(const unsigned char *uuid, const unsigned char *key, int index)
{
	struct tm tm;
	char conf_path[128] = {0};
	sscanf(tuya_uuid_and_key_find_file, "%04d-%02d-%02d.xls", &tm.tm_year, &tm.tm_mon, &tm.tm_mday);
	if ((tm.tm_year > 2021) && (tm.tm_year < 2099) && (tm.tm_mon > 0) && (tm.tm_mon < 13) && (tm.tm_mday > 0) && (tm.tm_mday < 32))
	{
		if (access(TUYA_UUID_AND_KEY_CONF_PATH, F_OK))
		{
			system("mkdir " TUYA_UUID_AND_KEY_CONF_PATH);
		}
		memset(tuya_uuid_and_key_find_file, 0, sizeof(tuya_uuid_and_key_find_file));
		sprintf(tuya_uuid_and_key_find_file, "%04d-%02d-%02d-%05d.conf", tm.tm_year, tm.tm_mon, tm.tm_mday, index);
		sprintf(conf_path, "%s%s", TUYA_UUID_AND_KEY_CONF_PATH, tuya_uuid_and_key_find_file);
		int fd = open(conf_path, O_CREAT | O_WRONLY);
		if (fd < 0)
		{
			LOG_RED("open %s failed \n", conf_path);
			return false;
		}

		char buffer[1024] = {0};
		memset(buffer, 0, sizeof(buffer));
		int len = sprintf(buffer, "%s %s", uuid, key);
		write(fd, buffer, len);
		close(fd);
		return true;
	}
	return false;
}


/***
**   日期:2022-05-27 16:35:28
**   作者: leo.liu
**   函数作用：保存uuid 与 key
**   参数说明:
***/
static bool tuya_xls_uuid_key_read(const xlsWorkSheet *sheet, int index)
{
	struct st_row_data *row = &sheet->rows.row[index];
	unsigned char *uid = row->cells.cell[0].str;
	unsigned char *key = row->cells.cell[1].str;
	// unsigned char *flg = row->cells.cell[2].str;	/* 是否已使用的标志 */

	LOG_CYAN("uid:[%s], %d, len:%d, key:[%s], len:%d\n", uid, uid[0], strlen((const char *)uid), key, strlen((const char *)key));

	if ((uid == NULL) || (key == NULL) || (uid[0] == 0) || (key[0] == 0))
	{
		LOG_RED("read uid/key is null \n");
		return false;
	}

	if((strlen((const char *)uid) == 0) || (strlen((const char *)key) == 0))
	{
		LOG_RED("read uid/key len is 0 \n");
		return false;
	}
	


	if (tuya_conf_uuid_key_save(uid, key, index) == false)
	{
		LOG_RED("save uuid and key to flash faild \n");
		return false;
	}


	
	
	return true;
}

/***
**   日期:2022-05-27 09:48:37
**   作者: leo.liu
**   函数作用：从xls中读取读取指定的文档
**   参数说明:
***/
bool tuya_key_and_key_xls_register(int index)
{
	bool reslut = true;
	/*****  已经有注册的uuid文档 *****/
	if (is_tuya_uuid_and_kay_register == true)
	{
		return false;
	}

	char xls_path[128] = {0};
	sprintf(xls_path, "%s/%s", SD_TUYA_XLS_PATH, tuya_uuid_and_key_find_file);
	xlsWorkBook *pxls_xls = xls_open(xls_path, "UTF-8");
	if (pxls_xls == NULL)
	{
		LOG_RED("unable to open %s \n", xls_path);
		msg_toast("unable to open file", 2, 10, -1);
		
		return false;
	}
	xlsWorkSheet *pxls_sheet = xls_getWorkSheet(pxls_xls, 0);
	xls_parseWorkSheet(pxls_sheet);

	/*****  索引从1开始 *****/
	LOG_CYAN("lastrow = %d \n", pxls_sheet->rows.lastrow);
	if ((index > pxls_sheet->rows.lastrow) || (index < 1))
	{
		reslut = false;
		LOG_RED("The number entered is greater than the maximum value %d > %d\n", index, pxls_sheet->rows.lastrow);
		msg_toast("The number entered is greater than the maximum value", 2, 10, -1);
		goto finish;
	}

	/*****  判断头文件 *****/
	if (tuya_xls_head_valid_check(pxls_sheet) == false)
	{
		LOG_RED("xls head invalid \n");
		
		reslut = false;
		goto finish;
	}

	/*****  保存指定的tuyaid *****/
	if (tuya_xls_uuid_key_read(pxls_sheet, index) == false)
	{
		LOG_RED("xls save failed index:%d \n", index);
		msg_toast("xls save failed", 2, 10, -1);
		reslut = false;
		goto finish;
	}

	is_tuya_uuid_and_kay_register = true;




finish:
	xls_close_WS(pxls_sheet);
	xls_close_WB(pxls_xls);
	return reslut;
}
/***
**   日期:2022-05-27 16:51:54
**   作者: leo.liu
**   函数作用：读取tuya的uuid和key
**   参数说明:
***/
bool tuya_uuid_and_key_read(char *uuid, char *key)
{
	if ((uuid == NULL) || (key == NULL) || (is_tuya_uuid_and_kay_register == false))
	{
		return false;
	}

	char conf_path[128] = {0};
	sprintf(conf_path, "%s%s", TUYA_UUID_AND_KEY_CONF_PATH, tuya_uuid_and_key_find_file);
	int fd = open(conf_path, O_RDONLY);
	if (fd < 0)
	{
		LOG_RED("open %s failed \n", conf_path);
		return false;
	}

	char buffer[1024] = {0};
	memset(buffer, 0, sizeof(buffer));
	read(fd, buffer, sizeof(buffer));
	close(fd);
	sscanf(buffer, "%s %s", uuid, key);
	return true;
}
/***
**   日期:2022-06-16 15:41:19
**   作者: leo.liu
**   函数作用：读取tuya序列号
**   参数说明:
***/
bool tuya_serial_number_get(char *serial)
{
	if (is_tuya_uuid_and_kay_register == false)
	{
		return false;
	}
	strcpy(serial, tuya_uuid_and_key_find_file);
	char *p = strchr(serial, '.');
	if (p == NULL)
	{
		return false;
	}
	p[0] = '\0';
	return true;
}


/*************************************************************************
 * @brief  查找tuya_key/ 路径下是否有 burn_config.txt
 * @date   2023-01-11 15:42
 * @author xiaole

 **************************************************************************/
bool tuya_key_auto_burn_file_check(void)
{
	if (access(BURN_CONFIG_PATH, F_OK) == 0)
	{
		LOG_WHITE("%s exists\n", BURN_CONFIG_PATH);

		return true;
	}

	LOG_WHITE("%s not found\n", BURN_CONFIG_PATH);

	return false;
}


/*************************************************************************
 * @brief  自动烧录
 * @date   2023-01-12 09:45
 * @author xiaole
 **************************************************************************/
bool tuya_key_auto_burn()
{
	if (access(BURN_CONFIG_PATH, F_OK) != 0)
	{
		LOG_CYAN("err: file %s not exists\n", BURN_CONFIG_PATH);
		return false;
	}

	bool ret = false;
	char tuya_index_str[] = "tuya_index";
	const char *r_buf = FileDataGet(tuya_index_str, BURN_CONFIG_PATH);

	if(r_buf != NULL)
	{
		LOG_CYAN("find %s\n", tuya_index_str);
		int index = atoi(r_buf);
		LOG_CYAN("rbuf:%s, index:%d\n", r_buf, index);

		ret = tuya_key_and_key_xls_register(index);

		if(ret == true)
		{
			LOG_CYAN("auto register success\n");
			tuya_uid_auto_burn_state_set(index);	/* 自动烧录 成功 */

			/* 更新文档内容 */
			char buf[8] = {0};
			sprintf(buf, "%d", index+1);
			FileDataSave(tuya_index_str, buf, BURN_CONFIG_PATH);
			system("sync");
		}
		else
		{
			LOG_CYAN("auto register fail\n");
			tuya_uid_auto_burn_state_set(index);	/* 自动烧录 失败 */
		}

	}
	else
	{
		LOG_CYAN("not found %s in file %s\n", tuya_index_str, BURN_CONFIG_PATH);
	}

	return ret;

	
}


/*************************************************************************
 * @brief  根据配置 是否清理tuya uid
 * @date   2023-03-18 08:21
 * @author xiaole
 * @note   在文件 'burn_config.txt' 写入 'clean_uid=1' ，识别到后， 会自动删除
 **************************************************************************/
bool check_tuya_clean_config()
{
	if (access(BURN_CONFIG_PATH, F_OK) != 0)
	{
		LOG_CYAN("%s not exists\n", BURN_CONFIG_PATH);
		return false;	
	}

	LOG_CYAN("check clean uid config start \n");
	char clean_config_str[]  = "clean_uuid=1";

	if(FileDataGet(clean_config_str, BURN_CONFIG_PATH))
	{
		LOG_CYAN("%s found in file:%s\n", clean_config_str, BURN_CONFIG_PATH);

		char cmd[32] = {0};
		sprintf(cmd, "rm -rf %s ", TUYA_UUID_AND_KEY_CONF_PATH);
		system(cmd);
		system("sync");
		LOG_YELLOW("%s\n", cmd);

	}
	else
	{
		LOG_CYAN("%s not found in file:%s\n", clean_config_str, BURN_CONFIG_PATH);
	}


	LOG_CYAN("check clean uid config done \n");
	return true;

}


/*************************************************************************
 * @brief  判断是否右tuya文档
 * @date   2023-03-18 08:27
 * @author xiaole
 * @return [true] 可进入系统
 		   [false] 需要重新注册
 * @note [1]在初始化前， 先检查是否需要清理uid
		 [2]查看是否已存在/已烧录有uid
		 [3]是否存在xls表格
 **************************************************************************/
bool tuya_key_and_uuid_init(void)
{
	check_tuya_clean_config();

	if (tuya_uuid_and_key_exist_check() == true)
	{
		return true;
	}

	return tuya_key_xls_exist_check() == true ? false : true;
}