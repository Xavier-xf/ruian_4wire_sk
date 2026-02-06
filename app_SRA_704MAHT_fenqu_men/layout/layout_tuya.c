#include "layout_define.h"
#include "user_gpio.h"
#include "tuya_ring_buffer.h"
#include "audio_output.h"

extern const unsigned char *get_rom_bin_base(void);
static void layout_tuya_task_func(lv_task_t *task)
{
    /* 没有视频上传到tuya， 上传黑屏 */
    // if (!is_video_sendto_tuya())
    // {
    //     unsigned char *data = (unsigned char *)(get_rom_bin_base() + ROM_UI_BLACK_192X144_H264);
    //     tuya_ipc_ring_buffer_append_data(0, data, ROM_UI_BLACK_192X144_H264_SIZE, 1, user_timestamp_get());
    // }
}

static void LAYOUT_ENTER_FUNC(tuya)
{
    LOG_WHITE("enter \n");

    tuya_talk_gpio_ctrl();

    static rom_bin_info image = rom_bin_info_get(ROM_UI_TUYA_TUYA_USING_PNG);
    lv_obj_t *img = lv_img_create(lv_scr_act(), NULL);
    lv_img_set_src(img, &image);
    lv_obj_align(img, NULL, LV_ALIGN_CENTER, 0, 0);

    audio_output_close();
    audio_output_open(AUDIO_CHANNEL_MONO, AK_AUDIO_SAMPLE_RATE_8000);
    lv_layout_task_create(layout_tuya_task_func, 500, LV_TASK_PRIO_MID, NULL);
}

static void LAYOUT_QUIT_FUNC(tuya)
{
    LOG_WHITE("exit \n");
}

CREATE_LAYOUT(tuya);