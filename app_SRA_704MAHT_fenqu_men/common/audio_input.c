#include "audio_input.h"
#include <pthread.h>
#include "ak_ai.h"
#include "string.h"
#include <unistd.h>
#include "user_time.h"
#include "user_common.h"
#include "audio_output.h"
#include "user_common.h"
#include "tuya/tuya_ring_buffer.h"
#include "tuya/tuya_g711_utils.h"
#include "tuya/tuya_api.h"

bool video_record_audio_write(unsigned char *data, int size);

static char audio_input_mask = 0x00;
static int audio_input_handle_id = -1;
static bool audio_input_capture = false;
static pthread_mutex_t audio_input_mutex;

static void audio_input_device_init(void)
{
	struct ak_audio_in_param ai_param;
	ai_param.pcm_data_attr.sample_bits = AK_AUDIO_SMPLE_BIT_16;
	ai_param.pcm_data_attr.channel_num = AUDIO_CHANNEL_MONO;
	ai_param.pcm_data_attr.sample_rate = AK_AUDIO_SAMPLE_RATE_8000; // AK_AUDIO_SAMPLE_RATE_8000;
	ai_param.dev_id = DEV_ADC;

	if (ak_ai_open(&ai_param, &audio_input_handle_id))
	{
		printf("ai open fail \n\r");
		return;
	}

	ak_ai_set_gain(audio_input_handle_id, 3);
	ak_ai_set_volume(audio_input_handle_id, 1);

	ak_ai_set_source(audio_input_handle_id, AI_SOURCE_MIC);

	extern struct ak_audio_nr_attr default_ai_nr_attr;
	ak_ai_set_nr_attr(audio_input_handle_id, &default_ai_nr_attr);
	ak_ai_enable_nr(audio_input_handle_id, 1);

	extern struct ak_audio_agc_attr default_ai_agc_attr;
	ak_ai_set_agc_attr(audio_input_handle_id, &default_ai_agc_attr);
	ak_ai_enable_agc(audio_input_handle_id, 1);

	extern struct ak_audio_aec_attr default_ai_aec_attr;
	ak_ai_set_aec_attr(audio_input_handle_id, &default_ai_aec_attr);
	ak_ai_enable_aec(audio_input_handle_id, 1);

	extern struct ak_audio_aslc_attr default_ai_aslc_attr;
	ak_ai_set_aslc_attr(audio_input_handle_id, &default_ai_aslc_attr);

	extern struct ak_audio_eq_attr default_ai_eq_attr;
	ak_ai_set_eq_attr(audio_input_handle_id, &default_ai_eq_attr);
	ak_ai_enable_eq(audio_input_handle_id, 0);
}

/***
** 日期: 2022-05-19 11:46
** 作者: leo.liu
** 函数作用：开启音频采集
** 返回参数说明：
***/
static void audio_input_device_open(void)
{
	ak_ai_get_handle_id(DEV_ADC, &audio_input_handle_id);
	ak_ai_clear_frame_buffer(audio_input_handle_id);
	ak_ai_start_capture(audio_input_handle_id);
	ak_ai_enable_aec(audio_input_handle_id, 0);
}

static void audio_input_device_close(void)
{
	ak_ai_stop_capture(audio_input_handle_id);
	ak_ai_enable_aec(audio_input_handle_id, 0);
	audio_input_handle_id = -1;
}
/***
** 日期: 2022-05-19 11:34
** 作者: leo.liu
** 函数作用：音频采集线程
** 返回参数说明：
***/
static void *audio_input_task(void *arg)
{
	struct frame ai_frame;
	printf("***** audio input task create sccess ! *****\n");
	audio_input_device_init();
	static int aec_enable_delay_count = 0;
	static unsigned char aec_enable_flag = 0x00;
	while (1)
	{
		pthread_mutex_lock(&audio_input_mutex);
		if ((audio_input_capture == false) && (audio_input_handle_id != -1))
		{
			audio_input_device_close();
			aec_enable_flag = 0x00;
			aec_enable_delay_count = 0;
			printf("##### audio input close success ! \n");
		}
		else if ((audio_input_capture == true) && (audio_input_handle_id == -1))
		{
			audio_input_device_open();
			aec_enable_flag = 0x00;
			aec_enable_delay_count = 0;
			printf("##### audio input open success ! \n");
		}

		if ((audio_input_capture == true) && (audio_input_handle_id != -1))
		{
			memset(&ai_frame, 0, sizeof(struct frame));
			if (ak_ai_get_frame(audio_input_handle_id, &ai_frame, 0) == 0)
			{

				if ((audio_input_mask & 0x01) && (audio_input_handle_id != -1))
				{
					video_record_audio_write(ai_frame.data, ai_frame.len);

					if ((aec_enable_flag == 0x01) && ((audio_input_mask & 0x02) == 0))
					{
						aec_enable_flag = 0x00;
						aec_enable_delay_count = 0;
						ak_ai_enable_aec(audio_input_handle_id, 0);
						printf("########## audio input aec dsiable ###############\n");
					}
				}
				if ((audio_input_mask & 0x02) && (audio_input_handle_id != -1))
				{
					if (tuya_api_client_num() > 0)
					{

						if ((aec_enable_flag != 0x01) && ((aec_enable_delay_count++) > 100))
						{
							ak_ai_enable_aec(audio_input_handle_id, 1);
							aec_enable_flag = 0x01;
							printf("########## audio input aec enable ###############\n");
						}
#if 0
						if(aec_enable_flag == 0x01)
						{
							unsigned char dst_data[1024] = {0};
							unsigned int dst_data_len = 0;
							tuya_g711_encode(1, (unsigned short *)ai_frame.data, ai_frame.len, dst_data, &dst_data_len);
							static UINT64_T pts = 0;
							pts++;
							LOG_BLUE("############time==[]########pts==[%llu]########\n",user_timestamp_get());

							tuya_ipc_ring_buffer_append_data(E_CHANNEL_AUDIO, dst_data, dst_data_len, E_AUDIO_FRAME, pts);
						}
#endif
#if 1

						unsigned char dst_data[1024] = {0};
						unsigned int dst_data_len = 0;
						if (aec_enable_flag != 0x01)
						{
							memset(ai_frame.data,0,ai_frame.len);
						}
						tuya_g711_encode(1, (unsigned short *)ai_frame.data, ai_frame.len, dst_data, &dst_data_len);
						tuya_ipc_ring_buffer_append_data(E_CHANNEL_AUDIO, dst_data, dst_data_len, E_AUDIO_FRAME, user_timestamp_get());

#endif
					}
				}
				ak_ai_release_frame(audio_input_handle_id, &ai_frame);
			}
		}
		pthread_mutex_unlock(&audio_input_mutex);

		usleep(10 * 1000);
	}
	return NULL;
}

/***
** 日期: 2022-05-19 11:32
** 作者: leo.liu
** 函数作用：音频采集设备
** 返回参数说明：
***/
bool audio_input_init(void)
{
	pthread_mutex_init(&audio_input_mutex, NULL);
	pthread_t thread_t;
	pthread_create(&thread_t, user_pthread_atter_get(), audio_input_task, NULL);
	return true;
}

/***
** 日期: 2022-05-19 11:33
** 作者: leo.liu
** 函数作用：音频打开采集
** 返回参数说明：
***/
bool audio_input_open(unsigned char mask)
{
	pthread_mutex_lock(&audio_input_mutex);
	if (audio_input_mask & mask)
	{
		pthread_mutex_unlock(&audio_input_mutex);
		return false;
	}
	audio_input_mask |= mask;
	pthread_mutex_unlock(&audio_input_mutex);
	return true;
}
/***
** 日期: 2022-05-19 11:34
** 作者: leo.liu
** 函数作用：音频关闭
** 返回参数说明：
***/
bool audio_input_close(unsigned char mask)
{
	pthread_mutex_lock(&audio_input_mutex);
	if ((audio_input_mask & mask) == 0x00)
	{
		pthread_mutex_unlock(&audio_input_mutex);
		return true;
	}
	audio_input_mask &= (~mask);
	pthread_mutex_unlock(&audio_input_mutex);
	return true;
}
/***
**   日期:2022-05-26 08:39:18
**   作者: leo.liu
**   函数作用：音频采集开关
**   参数说明:
***/
void audio_input_capture_enable(bool en)
{
	pthread_mutex_lock(&audio_input_mutex);
	audio_input_capture = en;
	pthread_mutex_unlock(&audio_input_mutex);
}
