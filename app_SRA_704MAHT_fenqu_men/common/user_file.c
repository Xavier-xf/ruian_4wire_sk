#include "user_file.h"
#include "ak_mem.h"
#include <dirent.h>
#include <pthread.h>
#include "string.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include "fcntl.h"
#include <sys/ioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include "unistd.h"
#include "user_common.h"
#include "user_time.h"
#include "lv_msg_event.h"
#include "user_gpio.h"
/***** sd文件最大数目 *****/
#define SD_MEDIA_NUM_MAX 10000

/***** flash的照片最大数目 *****/
#define FLASH_PHOTO_MAX 50

/***** 文件最大路径 *****/
#define MEDIA_PATH_MAX 128

/***** 文件名最大数目 *****/
#define FILE_NAME_MAX 23

static int sd_media_total = 0;
static int sd_media_new_total = 0;
static file_info *p_media_sd = NULL;

static int flash_media_total = 0;
static int flash_media_new_total = 0;
static file_info *p_media_flash = NULL;

/***** 判定sd卡是否插入 *****/
static bool is_media_sd_insert = false;
static bool is_media_sd_full = false;
static pthread_mutex_t file_list_mutex;

static bool sd_format_flg = false;
// static void sync_file_info();
/***
** 日期: 2022-05-17 10:58
** 作者: leo.liu
** 函数作用：缓存文件路径
** 返回参数说明：
***/
#define CHACHE_NAME ".conf"
#define SD_MEDIA_CACHE_PATH SD_MEDIA_PATH CHACHE_NAME
#define FLASH_MEDIA_CACHE_PATH FLASH_PHOTO_PATH CHACHE_NAME
#define FLASH_MEDIA_CACHE_BCAKUP_PATH FLASH_MEDIA_BCAKUP_PATH CHACHE_NAME
/***
** 日期: 2022-05-17 11:48
** 作者: leo.liu
** 函数作用：文件信息同步
** 返回参数说明：
***/
static bool _media_file_sync(file_type type)
{
	if (type != FILE_TYPE_FLASH_PHOTO)
	{
		system("rm -rf " SD_MEDIA_CACHE_PATH);
		int fd = open(SD_MEDIA_CACHE_PATH, O_CREAT | O_WRONLY);
		if (fd < 0)
		{
			LOG_RED("open %s failed \n", SD_MEDIA_CACHE_PATH);
			return false;
		}

		LOG_YELLOW("sync sd media file :%d \n", sd_media_total);
		write(fd, p_media_sd, sd_media_total * sizeof(file_info));
		close(fd);
	}
	else
	{
		system("rm -rf " FLASH_MEDIA_CACHE_PATH);
		int fd = open(FLASH_MEDIA_CACHE_PATH, O_CREAT | O_WRONLY);
		if (fd < 0)
		{
			LOG_RED("open %s failed \n", FLASH_MEDIA_CACHE_PATH);
			return false;
		}
		write(fd, p_media_flash, flash_media_total * sizeof(file_info));
		close(fd);
	}
	system("sync");
	return true;
}

/***
** 日期: 2022-05-17 10:53
** 作者: leo.liu
** 函数作用：根据.conf扫描其中的文件信息
** 返回参数说明：
***/
static bool _media_file_load(file_info *pinfo, const char *cache_dir, int *ptotal, int *pnew_total, int num_file_max, const char *file_path, file_type type)
{
	(*ptotal) = (*pnew_total) = 0;

	int fd = open(cache_dir, O_RDONLY);
	if (fd < 0)
	{
		LOG_RED("open %s failed \n", cache_dir);
		return false;
	}

	bool need_sync = false;
	char file[128];
	int read_len = 0;
	file_info info;
	int read_size = sizeof(file_info);
	while ((read_len = read(fd, &info, read_size)) == read_size)
	{
		sprintf(file, "%s%s", file_path, info.file_name);
		struct stat st;
		memset(&st, 0, sizeof(st));
		if (1) //(stat(file, &st) == 0) //// if (access(file, F_OK) == 0)
		{
			*pinfo = info;
			(*ptotal)++;
			if (info.is_new == true)
			{
				(*pnew_total)++;
			}
			if ((*ptotal) >= num_file_max)
			{
				break;
			}
			pinfo++;
		}
		else if (need_sync == false)
		{
			LOG_RED("%s not exist \n", file);
			need_sync = true;
		}
	}
	close(fd);
	if (need_sync == true)
	{
		_media_file_sync(type);
	}

	LOG_YELLOW("scanf %s :total:%d,new total:%d\n", cache_dir, *ptotal, *pnew_total);
	return true;
}

/***
** 日期: 2022-05-17 10:48
** 作者: leo.liu
** 函数作用：媒体文件扫描
** 返回参数说明：
***/
static bool _scan_media_file(file_type type)
{
	char *cache_dir = NULL;
	char *file_path = NULL;
	file_info *info;
	int *p_total;
	int *p_new_total;
	int num_file_max = 0;
	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		cache_dir = FLASH_MEDIA_CACHE_PATH;
		info = p_media_flash;
		flash_media_total = flash_media_new_total = 0;
		p_total = &flash_media_total;
		p_new_total = &flash_media_new_total;
		num_file_max = FLASH_PHOTO_MAX;
		file_path = FLASH_PHOTO_PATH;
		if (access(file_path, F_OK) != 0)
		{
			/***** 文件夹不存在 *****/
			LOG_YELLOW("mkdir " FLASH_PHOTO_PATH "\n");
			system("mkdir " FLASH_PHOTO_PATH);
			return false;
		}
	}
	else if (type != FILE_TYPE_FLASH_PHOTO)
	{
		cache_dir = SD_MEDIA_CACHE_PATH;
		info = p_media_sd;
		sd_media_total = sd_media_new_total = 0;
		p_total = &sd_media_total;
		p_new_total = &sd_media_new_total;
		num_file_max = SD_MEDIA_NUM_MAX;
		file_path = SD_MEDIA_PATH;
		if (access(file_path, F_OK) != 0)
		{
			/***** 文件夹不存在 *****/
			LOG_YELLOW("mkdir " SD_MEDIA_PATH "\n");
			system("mkdir " SD_MEDIA_PATH);
			return false;
		}
	}
	else
	{
		return false;
	}

	return _media_file_load(info, cache_dir, p_total, p_new_total, num_file_max, file_path, type);
}

/***
** 日期: 2022-05-17 11:07
** 作者: leo.liu
** 函数作用：判断sd卡是否已经插入
** 返回参数说明：
***/
static bool _media_sd_insert_check(void)
{
	if(access("/dev/mmcblk0p1", F_OK) == 0)
	{
		return true;
	}

	if(access("/dev/mmcblk0", F_OK) == 0)
	{
		return true;
	}
	
	return false;
}

/***
** 日期: 2022-05-17 11:12
** 作者: leo.liu
** 函数作用：创建文件夹
** 返回参数说明：
***/
static void _media_dir_create(const char *path)
{
	char buf[128] = {0};
	sprintf(buf, "mkdir %s", path);
	system(buf);
}

/***
** 日期: 2022-05-17 11:24
** 作者: leo.liu
** 函数作用：格式化sd
** 返回参数说明：
***/
static void _media_sd_format(void)
{
	printf("##### start fomrat sdcard ##### \n");
	// system("rm -rf " SD_MEDIA_PATH);//wxj 格式前不用删除文件，耗时操作
	system("umount " SD_BASE_PATH);

	// system("cd /");
	
    // system("rm -rf /mnt/tf/*");

	// system("mkdosfs -F 32 -n SRA-704MAHT /dev/mmcblk0 ");
	system("mkdosfs -F 32 -I /dev/mmcblk0 -n SRA-704MAHT ");
	system("sync");
	printf("##### finish fomrat sdcard ##### \n");
}

/***
** 日期: 2022-05-17 11:34
** 作者: leo.liu
** 函数作用：判断sd卡是否已经满
** 返回参数说明：
***/
static bool _media_sd_full_check(void)
{
	struct statfs sta;

	int total = 0;
	int free = 0;

	if (0 != statfs(SD_BASE_PATH, &sta))
	{
		return false;
	}

	if (sta.f_bsize >= 1024)
	{
		total = (int)((sta.f_bsize / 1024) * sta.f_blocks);
		free = (int)((sta.f_bsize / 1024) * sta.f_bavail);
	}
	else
	{
		total = (int)((sta.f_blocks / 1024) * sta.f_bsize);
		free = (int)((sta.f_bavail / 1024) * sta.f_bsize);
	}
	printf("============= sdcard disk:total:%0.2fM/ free:%0.2fM =============\n", total / 1024.0, free / 1024.0);
	return (free < 102400) ? true : false;
}

/***
** 日期: 2022-05-17 11:39
** 作者: leo.liu
** 函数作用：删除一个文件
** 返回参数说明：
***/
static bool _media_file_delete(file_type type, int index)
{
	file_info *info  = NULL;
	file_info *array = NULL;
	int *ptotal      = NULL;
	int *p_new_total = NULL;
	char file_path[MEDIA_PATH_MAX] = {0};

	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		if (index >= flash_media_total)
		{
			return false;
		}
		array = p_media_flash;
		info  = &p_media_flash[index];
		strcpy(file_path, FLASH_PHOTO_PATH);
		strcat(file_path, info->file_name);

		ptotal = &flash_media_total;
		p_new_total = &flash_media_new_total;
	}
	else
	{
		if (index >= sd_media_total)
		{
			return false;
		}
		array = p_media_sd;
		info = &p_media_sd[index];
		strcpy(file_path, SD_MEDIA_PATH);
		strcat(file_path, info->file_name);

		ptotal = &sd_media_total;
		p_new_total = &sd_media_new_total;
	}

	if ((*ptotal) <= 0)
	{
		return false;
	}

	if ((info->is_new == true) && ((*p_new_total) > 0))
	{
		(*p_new_total)--;
	}
	if (access(file_path, F_OK) == 0)
	{
		remove(file_path);
	}

	LOG_YELLOW("remove [%d]->%s \n", index, file_path);

	if (index < ((*ptotal) - 1))
	{
		memmove(&array[index], &array[index + 1], (((*ptotal) - 1) - index) * sizeof(file_info));
	}
	(*ptotal)--;
	_media_file_sync(type);
	return true;
}



/*************************************************************************
 * @brief  挂载SD卡
 * @date   2023-02-03 08:02
 * @author xiaole
 **************************************************************************/
void mount_sdcard_func()
{
	/* 创建路径 */
	if (access(SD_BASE_PATH, F_OK) != 0)
	{
		_media_dir_create(SD_BASE_PATH);
	}

	/***** 根据sd卡的分区 优先挂载 p1分区 *****/
	if(access("/dev/mmcblk0p1", F_OK) == 0)
	{
		LOG_YELLOW("mount /dev/mmcblk0p1 " SD_BASE_PATH "\n");
		system("mount /dev/mmcblk0p1 " SD_BASE_PATH);
	}
	else if(access("/dev/mmcblk0", F_OK) == 0)
	{
		LOG_YELLOW("mount /dev/mmcblk0 " SD_BASE_PATH "\n");
		system("mount /dev/mmcblk0 " SD_BASE_PATH);
	}

}

/***
** 日期: 2022-05-17 10:46
** 作者: leo.liu
** 函数作用：文件系统检测任务
** 返回参数说明：
***/
static void *media_filelist_task(void *arg)
{
	bool insert = false;
	printf("***** media file task create sccess ! *****\n");
	while (1)
	{
		insert = _media_sd_insert_check();
		if (insert != is_media_sd_insert)
		{
			is_media_sd_insert = insert;
			if (is_media_sd_insert == true)
			{
				
				/* 挂载SD卡 */
				mount_sdcard_func();
				
				if (access(SD_MEDIA_PATH, F_OK) != 0)
				{
					_media_dir_create(SD_MEDIA_PATH);
				}

				_scan_media_file(FILE_TYPE_VIDEO);
				// sync_file_info();//wxj 每次插卡不用扫描同步媒体文件，太耗时，会影响其他操作
				is_media_sd_full = false;
				if (_media_sd_full_check() == true)
				{
					printf("sd space full \n");
					is_media_sd_full = true;
				}
			}
			else
			{
				is_media_sd_full = false;
				system("umount " SD_BASE_PATH);
			}
			lv_msg_send_cmd(MSG_EVENT_CMD_SD_STATE, 0, 0);
		}
		
		if (sd_format_flg == true)
		{
			if (is_media_sd_insert == false)
			{
				sd_format_flg = false;
			}
			else
			{
				pthread_mutex_lock(&file_list_mutex);
				is_media_sd_insert = false;
				is_media_sd_full = false;
				pthread_mutex_unlock(&file_list_mutex);
				_media_sd_format();
				sd_format_flg = false;


			}
		}
		usleep(50 * 1000);
	}
	return NULL;
}

/***
** 日期: 2022-05-17 10:40
** 作者: leo.liu
** 函数作用：媒体文件初始化
** 返回参数说明：
***/
void media_file_list_init(void)
{
	p_media_sd    = (file_info *)ak_mem_alloc(MODULE_ID_APP, sizeof(file_info) * SD_MEDIA_NUM_MAX);
	p_media_flash = (file_info *)ak_mem_alloc(MODULE_ID_APP, sizeof(file_info) * FLASH_PHOTO_MAX);

	pthread_mutex_init(&file_list_mutex, NULL);

	_scan_media_file(FILE_TYPE_FLASH_PHOTO);
	pthread_t thread_t;
	pthread_create(&thread_t, user_pthread_atter_get(), media_filelist_task, NULL);
}

/***
** 日期: 2022-05-17 11:26
** 作者: leo.liu
** 函数作用：判断sd插入
** 返回参数说明：
***/
bool media_sdcard_insert_check(void)
{
	pthread_mutex_lock(&file_list_mutex);
	bool insert = is_media_sd_insert;
	pthread_mutex_unlock(&file_list_mutex);
	return insert;
}
/***
** 日期: 2022-05-17 14:40
** 作者: leo.liu
** 函数作用：判断sd文件是否已经满
** 返回参数说明：
***/
bool media_sdcard_full_check(void)
{
	pthread_mutex_lock(&file_list_mutex);
	bool full = is_media_sd_full;
	pthread_mutex_unlock(&file_list_mutex);
	return full;
}
/***
** 日期: 2022-05-17 11:28
** 作者: leo.liu
** 函数作用：创建一个文件
** 返回参数说明：
***/
bool media_file_create(file_type type, char ch, char mode, char *file_path)
{
	pthread_mutex_lock(&file_list_mutex);
	if ((type != FILE_TYPE_FLASH_PHOTO) && (is_media_sd_insert == false))
	{
		pthread_mutex_unlock(&file_list_mutex);
		return false;
	}

	file_info *p_array = NULL;
	char *path = NULL;
	if (type != FILE_TYPE_FLASH_PHOTO)
	{
		/***** 判断sd容量 *****/
		while ((sd_media_total >= SD_MEDIA_NUM_MAX) || (_media_sd_full_check() == true))
		{

			_media_file_delete(type, 0);

			if (sd_media_total < 1)
			{
				break;
			}
		}
		path = SD_MEDIA_PATH;
		p_array = &p_media_sd[sd_media_total];
		sd_media_total++;
		sd_media_new_total++;
	}
	else
	{
		if (flash_media_total >= FLASH_PHOTO_MAX)
		{
			_media_file_delete(type, 0);
		}
		path = FLASH_PHOTO_PATH;
		p_array = &p_media_flash[flash_media_total];
		flash_media_total++;
		flash_media_new_total++;
	}

	p_array->ch = ch;
	p_array->is_new = true;
	p_array->mode = mode;
	p_array->type = type;

	struct tm date;
	user_time_read(&date);

	int count = 0;
	do
	{

		snprintf(p_array->file_name, MEDIA_PATH_MAX, "%02d%02d%02d-%02d%02d%02d-%d%d%s",
			 date.tm_year % 100,
			 date.tm_mon,
			 date.tm_mday,
			 date.tm_hour,
			 date.tm_min,
			 date.tm_sec,
			 ch,
			 mode,
			 type == FILE_TYPE_VIDEO ? VIDEO_DOT : PHOTO_DOT);

		strcpy(file_path, path);

		strcat(file_path, p_array->file_name);

		date.tm_sec++;
		date.tm_sec %= 60;
		count++;

	} while (access(file_path, F_OK) == 0);


	if (count > 60)
	{
		pthread_mutex_unlock(&file_list_mutex);
		return false;
	}

	_media_file_sync(type);
	pthread_mutex_unlock(&file_list_mutex);

	return true;
}

/***
** 日期: 2022-05-17 13:36
** 作者: leo.liu
** 函数作用：文件总数获取
** 返回参数说明：
***/
bool media_file_total_get(file_type type, int *total, int *new_total)
{
	bool reslut = true;
	pthread_mutex_lock(&file_list_mutex);
	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		if (total != NULL)
		{
			*total = flash_media_total;
		}
		if (new_total != NULL)
		{
			*new_total = flash_media_new_total;
		}
	}
	else
	{
		if (is_media_sd_insert == false)
		{
			reslut = false;
			goto finish;
		}

		if (total != NULL)
		{
			*total = sd_media_total;
		}
		if (new_total != NULL)
		{
			*new_total = sd_media_new_total;
		}
	}
finish:
	pthread_mutex_unlock(&file_list_mutex);
	return reslut;
}
/***
** 日期: 2022-05-17 13:44
** 作者: leo.liu
** 函数作用：清除新文件标志
** 返回参数说明：
***/
bool media_file_new_clear(file_type type, int index)
{
	pthread_mutex_lock(&file_list_mutex);
	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		if (index >= flash_media_total)
		{
			pthread_mutex_unlock(&file_list_mutex);
			return false;
		}

		if ((p_media_flash[index].is_new != false) && (flash_media_new_total > 0))
		{
			flash_media_new_total--;
			p_media_flash[index].is_new = false;
			_media_file_sync(type);
		}
	}
	else
	{
		if ((is_media_sd_insert == false) || (index >= sd_media_total))
		{
			pthread_mutex_unlock(&file_list_mutex);
			return false;
		}
		if ((p_media_sd[index].is_new != false) && (sd_media_new_total > 0))
		{
			sd_media_new_total--;
			p_media_sd[index].is_new = false;
			_media_file_sync(type);
		}
	}
	pthread_mutex_unlock(&file_list_mutex);
	return true;
}

/***
** 日期: 2022-05-17 13:53
** 作者: leo.liu
** 函数作用：删除一个文件
** 返回参数说明：
***/
bool media_file_delete(file_type type, int index)
{
	pthread_mutex_lock(&file_list_mutex);
	bool reslut = _media_file_delete(type, index);
	pthread_mutex_unlock(&file_list_mutex);
	return reslut;
}
/***
** 日期: 2022-05-17 13:54
** 作者: leo.liu
** 函数作用：判断该文件是否存在
** 返回参数说明：
***/
bool media_file_bad_check(const char *file)
{
	//pthread_mutex_lock(&file_list_mutex);
	if (access(file, F_OK) != 0)
	{
		printf("-------------file is %s\n",file);
		if (strstr(file, SD_MEDIA_PATH) != NULL)
		{
			for (int i = (sd_media_total - 1); i >= 0; i++)
			{
				if (strstr(file, p_media_sd[i].file_name) != NULL)
				{
					_media_file_delete(FILE_TYPE_VIDEO, i);
					break;
				}
				
			}
		}
		else if (strstr(file, FLASH_PHOTO_PATH) != NULL)
		{
			for (int i = (flash_media_total - 1); i >= 0; i++)
			{
				if (strstr(file, p_media_flash[i].file_name) != NULL)
				{
					_media_file_delete(FILE_TYPE_FLASH_PHOTO, i);
					break;
				}
			}
		}
	}
	//pthread_mutex_unlock(&file_list_mutex);
	return true;
}

/**
 * @函数功能：文件信息同步
 * 文件可能在PC端删除了，造成文件信息不同步
 */
// static void sync_file_info()
// {
// 	LOG_YELLOW("sync file info\n");
// 	char file[128] = {0};
// 	const file_info *pinfo;
// 	for(int i=0;i<sd_media_total;i++)
// 	{
// 		pinfo = media_file_info_get(FILE_TYPE_VIDEO, i);
// 		strcpy(file, SD_MEDIA_PATH);
// 		strcat(file, pinfo->file_name);
// 		if (access(file, F_OK) != 0)
// 		{
// 			media_file_delete(FILE_TYPE_VIDEO,i);
// 			i--;
// 		}
// 	}

// }

/***
**   日期:2022-05-23 09:51:21
**   作者: leo.liu
**   函数作用：获取格式化sd卡状态
**   参数说明:
***/
bool media_format_sd_state(void)
{
	bool   state = sd_format_flg;
	return state;
}
/***
**   日期:2022-05-23 09:58:49
**   作者: leo.liu
**   函数作用：格式话sd卡
**   参数说明:
***/
void media_format_sd(void)
{
	sd_format_flg = true;
}

/***
**   日期:2022-05-23 14:34:43
**   作者: leo.liu
**   函数作用：获取文件信息
**   参数说明:
***/
const file_info *media_file_info_get(file_type type, int index)
{
	const file_info *pinfo = NULL;
	pthread_mutex_lock(&file_list_mutex);
	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		if (index < flash_media_total)
		{
			pinfo = &p_media_flash[index];
		}
		else
		{
			printf("find flash media index:%d failed \n", index);
		}
	}
	else
	{
		if ((is_media_sd_insert == true) && (index < sd_media_total))
		{
			pinfo = &p_media_sd[index];
		}
		else
		{
			printf("find sd media index:%d failed \n", index);
		}
	}
	pthread_mutex_unlock(&file_list_mutex);
	return pinfo;
}
/***
**   日期:2022-06-15 11:14:00
**   作者: leo.liu
**   函数作用：删除所有文件
**   参数说明:
***/
bool media_file_delete_all(file_type type, bool all)
{
	pthread_mutex_lock(&file_list_mutex);
	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		system("rm -rf " FLASH_PHOTO_PATH);
		system("rm -rf " FLASH_MEDIA_CACHE_PATH);
		_scan_media_file(type);
	}
	else if (all == true)
	{
		system("rm -rf " SD_MEDIA_PATH);
		system("rm -rf " SD_MEDIA_CACHE_PATH);
		system("fsync -d /mnt/tf");
		_scan_media_file(type);
	}
	else if (is_media_sd_insert == true)
	{
		/* int total = sd_media_total; */
		int i = 0;
		while ( i < sd_media_total)
		{
			if (type == p_media_sd[i].type)
			{
				/* char file_path[128] = {SD_MEDIA_PATH};
				strcat(file_path, p_media_sd[i].file_name);
				remove(file_path); */
				_media_file_delete(type,i);
			}
			else
			{
				i++;
			}
		}
		/* system("sync");
		_scan_media_file(type); */
	}
	pthread_mutex_unlock(&file_list_mutex);
	return true;
}


bool flash_backup_to_sd()
{
	if(!(_media_sd_insert_check()) || !(flash_media_total>0))
	{
		return false;
	}

	mount_sdcard_func();

	if (access(FLASH_MEDIA_BCAKUP_PATH, F_OK) != 0)
	{
		/***** 文件夹不存在 *****/
		LOG_YELLOW("mkdir " FLASH_MEDIA_BCAKUP_PATH "\n");
		system("mkdir " FLASH_MEDIA_BCAKUP_PATH);
	}
	int fd_flash = open(FLASH_MEDIA_CACHE_PATH, O_CREAT | O_WRONLY);
	int fd_sd_backup_cache = open(FLASH_MEDIA_CACHE_BCAKUP_PATH, O_CREAT | O_WRONLY |O_APPEND);

	if (fd_flash < 0)
	{
		LOG_YELLOW("open %s failed \n", FLASH_MEDIA_CACHE_PATH);
		return false;
	}
	
	if (fd_sd_backup_cache < 0)
	{
		LOG_YELLOW("open %s failed \n", SD_MEDIA_CACHE_PATH);
		return false;
	}

	write(fd_sd_backup_cache, p_media_flash, flash_media_total * sizeof(file_info));

	system("cp -r " FLASH_PHOTO_PATH "* " FLASH_MEDIA_BCAKUP_PATH);
	// system("cat /mnt/tf/media/.conf");//wxj cat命令会打印conf文件里的文本，耗时操作
	system("rm -rf " FLASH_PHOTO_PATH);
	

	close(fd_flash);
	close(fd_sd_backup_cache);
	_scan_media_file(FILE_TYPE_FLASH_PHOTO);
	return true;
}
