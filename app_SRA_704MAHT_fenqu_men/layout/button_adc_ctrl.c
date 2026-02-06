#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
#include <pthread.h>


#include "user_common.h"
#include "lv_msg_event.h"
#include "user_time.h"
#include "ringplay.h"
#include "../../_wasApp/wasApp.h"
#include "layout_define.h"


#define FILE_PATH_MAX 64
#define AK_SAR_ADC_PATCH "/sys/bus/iio/devices/iio:device0/in_voltage%d_raw"

#define SAR_ADC_KEY_1_BASE          (1220)
#define SAR_ADC_KEY_2_BASE          (0)
#define SAR_ADC_KEY_3_BASE          (1920)
#define SAR_ADC_KEY_4_BASE          (2390)
#define SAR_ADC_KEY_5_BASE          (690)

#define SAR_ADC_VOLTAGE_OFFSET      (250)
#define BUTTON_DOWN_EVENT_DELAY     (300)





/*************************************************************************
 * @brief  获取电压值
 * @date   2023-01-06 09:56
 **************************************************************************/
static int ak_sardac_read_channel_data(int channel, char *result, int count)
{
    int fd = -1;
    int ret = 0;
    char path[FILE_PATH_MAX] = {0};

    memset(path, 0, FILE_PATH_MAX);
    sprintf(path, AK_SAR_ADC_PATCH, channel);

    if (!access(path, F_OK)) 
    {
        fd = open(path, O_RDONLY);
        if (fd < 0) 
        {
            LOG_RED("open %s: %s\n", path, strerror(errno));
            return -EPERM;
        }

        ret = read(fd, result, count);
        if (ret < 0) 
        {
            close(fd);
            LOG_RED("read %s: %s\n", path, strerror(errno));
            return ret;
        }

        close(fd);
    }
    else 
    {
        return -ENOENT;
    }
    return 0;
}


/*************************************************************************
 * @brief  检测adc
 * @date   2023-01-06 09:56
 * @author xiaole
 **************************************************************************/
// uint8_t key_val[5] = {0};
// uint8_t key_time = 0;
static void *saradc_voltage_det_thread(void *arg)
{
    int opt_val = 0;
    char value[FILE_PATH_MAX] = {0};
    int channel = 0;
    int voltage = 0;
    bool key_down = false;

    unsigned long long button_down_ts = 0;
    unsigned long long button_up_ts   = 0;


    printf("***** saradc voltage det thread create success ! *****\n");
    while(1)
    {
        memset(value, 0, FILE_PATH_MAX);
        opt_val = ak_sardac_read_channel_data(channel, value, FILE_PATH_MAX);      
        if (opt_val) 
        {
            if (opt_val == (-ENOENT))
            {
                LOG_RED("CHANNEL_%d: no such channel\n", channel);

            }
            else if (opt_val == (-EPERM))
            {
                LOG_RED("CHANNEL_%d: no permission\n", channel);

            }
            else
            {
                LOG_RED("CHANNEL_%d fail to get value\n", channel);

            }
                
        } 

        voltage = atoi(value);
        // printf("=============voltage:%d\n", voltage);
        if(voltage != 2999 && (abs(button_up_ts - button_down_ts) > BUTTON_DOWN_EVENT_DELAY)) // 
        {
            // if(key_time == 0)//第一次读电平需要消抖
            usleep(1000*20);
            ak_sardac_read_channel_data(channel, value, FILE_PATH_MAX);
            voltage = atoi(value);
            // printf("======================================%d\n", voltage);
            standby_timer_restart(true);
            if(901 < voltage &&  voltage < 1550 && voltage != 2999)         /* KEY_1  */
            {
                key_down = true;
                button_down_ts = user_timestamp_us_get();
                lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 1, 0);
                touch_sound_play(NULL, NULL);
                // key_val[key_time] = 1;
                // key_time++;
            }
            else if(-300 < voltage &&  voltage < 300 && voltage != 2999)     /* KEY_2  */
            {
                key_down = true;
                button_down_ts = user_timestamp_us_get();
                lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 2, 0);
                touch_sound_play(NULL, NULL);
                // key_val[key_time] = 2;
                // key_time++;
            }
            else if(1551 < voltage &&  voltage < 2130 && voltage != 2999)     /* KEY_3  */
            {
                key_down = true;
                button_down_ts = user_timestamp_us_get();
                lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 3, 0);
                touch_sound_play(NULL, NULL);
                // key_val[key_time] = 3;
                // key_time++;
            }
            else if(2131 < voltage &&  voltage < 2600 && voltage != 2999)     /* KEY_4  */
            {
                key_down = true;
                button_down_ts = user_timestamp_us_get();
                lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 4, 0);
                touch_sound_play(NULL, NULL);
                // key_val[key_time] = 4;
                // key_time++;
            }
            else if(301 < voltage &&  voltage < 900)     /* KEY_5  */
            {
                key_down = true;
                button_down_ts = user_timestamp_us_get();
                lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 5, 0);
                touch_sound_play(NULL, NULL);
                // key_val[key_time] = 5;
                // key_time++;
            }
            else
            {
                LOG_RED("err voltage is unknow:%d \n", voltage);
            }

            // if(key_time == 5)
            // {
            //     int key_total = 0;
            //     for(int i=0;i<5;i++)
            //     {
            //         key_total += key_val[i];
            //     }

            //     if(key_total >= 5 && key_total < 10)
            //     {
            //         lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 1, 0);
            //         touch_sound_play(NULL, NULL);
            //     }
            //     else if(key_total >= 10 && key_total < 15)
            //     {
            //         lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 2, 0);
            //         touch_sound_play(NULL, NULL);
            //     }
            //     else if(key_total >= 15 && key_total < 20)
            //     {
            //         lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 3, 0);
            //         touch_sound_play(NULL, NULL);
            //     }
            //     else if(key_total >= 20 && key_total < 25)
            //     {
            //         lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 4, 0);
            //         touch_sound_play(NULL, NULL);
            //     }
            //     else if(key_total >= 25 && key_total < 30)
            //     {
            //         lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 5, 0);
            //         touch_sound_play(NULL, NULL);
            //     }
            // }

        }
        else if(voltage == 2999)
        {
            if(key_down == true)
            {
                // key_time = 0;
                key_down = false;
                lv_msg_send_cmd(MSG_EVENT_BUTTON_DOWN, 6, 0);
            }
            button_up_ts = user_timestamp_us_get();
        }

        usleep(1000*10);
    }

    return NULL;
    
}


/*************************************************************************
 * @brief  初始化ADC
 * @date   2023-01-06 09:55
 * @author xiaole
 **************************************************************************/
void init_saradc(void)
{
    system("insmod /usr/modules/ak_saradc.ko");

    pthread_t thread_t;
    pthread_create(&thread_t, user_pthread_atter_get(), saradc_voltage_det_thread, NULL);

}