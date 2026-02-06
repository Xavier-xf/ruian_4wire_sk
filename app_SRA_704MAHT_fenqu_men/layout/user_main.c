
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>
#include <mqueue.h>
#include <ctype.h>

#include "ak_common_graphics.h"
#include "ak_common.h"
#include "ak_tde.h"

#include "user_common.h"
#include "layout_define.h"
#include "lv_msg_event.h"
#include "ringplay.h"
// #include "ak_its.h"
#include "ak_ats.h"

extern void lv_init(void);
extern void lv_display_init(void);
extern void lv_port_indev_init(void);

extern void upgrade_check_firmware(void);


char RELEASE_DATE[24];


// 快速进入系统的标志位
// bool LEO_FAST_ENTER_SYSTEM_FLAG = false;


/*************************************************************************
 * @brief  通过编译时间 来更新 RELEASE_DATE
 * @date   2023-01-11 08:51
 * @author xiaole
 **************************************************************************/
static void _release_date_update(void)
{
	memset(RELEASE_DATE, 0, sizeof(RELEASE_DATE));
	sprintf(RELEASE_DATE, "%s", __DATE__);		/* Mar 18 2023 */
}

/***
** 日期: 2022-04-22 15:31
** 作者: leo.liu
** 函数作用：打印当前项目的相关信息
** 返回参数说明：
***/
static void project_printf(void)
{
	_release_date_update();

	printf("********************************\n");
	printf("***** project: SRA-704MAHT *****\n");
	printf("***** author:  leo         *****\n");
	printf("***** date:    %s *****\n", RELEASE_DATE);
	printf("********************************\n");

	
	system("insmod /usr/modules/ak_fb.ko");

}


// static void start_daemon_process(void)
// {
// 	FILE *fp = popen("ps aux | grep daemon_process.sh | grep -v grep | wc -l", "r");
// 	char buffer[3] = {0};
// 	fgets(buffer, sizeof(buffer), fp);
// 	pclose(fp);
// 	if (buffer[0] != '1')
// 	{
// 		system("killall daemon_process.sh");
// 		system("/usr/sbin/daemon_process.sh &");
// 	}
// }



/***
** 日期: 2022-04-23 08:12
** 作者: leo.liu
** 函数作用：平台接口初始化
** 返回参数说明：
***/
static void platform_sdk_init(void)
{
	sdk_run_config config;

	memset(&config, 0, sizeof(sdk_run_config));
	ak_sdk_init(&config);

#if (0)	/* 1-开启图像调节 */
	config.isp_tool_server_flag = 1;
	ak_sdk_init(&config);
	ak_its_start(1111);
#endif



#if (AK_ATS_START_ENABLE)
	/* 设置消回声网络端口 */
	LOG_CYAN("################### ak ats start(8012)\n");
	ak_ats_start(8012);
#endif

	/***** 打开tde 模块 ******/
	ak_tde_open();
}

static void *lv_sys_tick_task(void *arg)
{
	struct timeval tv1, tv2;
	gettimeofday(&tv2, NULL);

	while (1)
	{
		gettimeofday(&tv1, NULL);
		lv_tick_inc(tv1.tv_sec * 1000 + tv1.tv_usec / 1000 - tv2.tv_sec * 1000 - tv2.tv_usec / 1000);
		gettimeofday(&tv2, NULL);
		usleep(1000);
	}

	return NULL;
}

/***
** 日期: 2022-04-25 14:22
** 作者: leo.liu
** 函数作用：lvgl的任务调度以及心跳包线程
** 返回参数说明：
***/
static void lv_task_scheduling_start(void)
{
	pthread_t task_id;

	goto_layout(pLAYOUT(logo));
	pthread_create(&task_id, user_pthread_atter_get(), lv_sys_tick_task, NULL);

	while (1)
	{
		lv_task_handler();
		usleep(1000);
	}
}

static void start_daemon_process(void)
{
	// return;
    FILE *fp = popen("ps aux | grep daemon_client | grep -v grep | wc -l", "r");  
    if (fp == NULL) {  
        perror("popen");  
        return ;  
    }  
  
    char buffer[128] = {0}; // 足够大的缓冲区来存储输出  
    if (fgets(buffer, sizeof(buffer), fp) == NULL) {  
        perror("fgets");  
        pclose(fp);  
        return ;  
    }  
  
    // 去除可能的尾随换行符和空格  
    size_t len = strlen(buffer);  
    while (len > 0 && (buffer[len-1] == '\n' || buffer[len-1] == ' ')) {  
        buffer[--len] = '\0';  
    }  
  
    // 将字符串转换为整数  
    int count = atoi(buffer);  
  
    pclose(fp);  
  
    // 判断守护进程是否启动（即数量是否大于0）  
    if (count > 1) {  
	{
		printf("start runing daemon_client processes.\n");  
		system("killall daemon_client");
		system("./app/app/daemon_client &");
	}
    } else if (count == 1) { 
        printf("daemon_client processes are running.\n");  
    } else
	{
		printf("start runing daemon_client processes.\n");  
		system("./app/app/daemon_client &");
	} 
  
    return ;  

}


/***
** 日期: 2022-04-22 15:30
** 作者: leo.liu
** 函数作用：主函数入口
** 返回参数说明：
***/
int main(int argc, char *argv[])
{
	project_printf();
	start_daemon_process();

	user_data_init();			

	system("insmod /usr/modules/ak_gui.ko");
	
	platform_sdk_init();

	/***** 初始化LVGL *****/
	lv_init();
	lv_display_init();
	//lv_port_indev_init();



	/***** 开启app系统调度 *****/
	lv_event_task_init();
	lv_task_scheduling_start();
	return 0;
}
