#ifndef _LAYOUT_PLAYBACK_H
#define _LAYOUT_PLAYBACK_H

void layout_playback_sdcard_event(void);
int playback_pview_item_get(void);
void playback_pview_item_set(int item);
void playbacK_left_btn_create(int obj_id, void (*callback)(lv_obj_t *), int x, int y, int w, int h);
void playback_right_btn_create(int obj_id, void (*callback)(lv_obj_t *), int x, int y, int w, int h);
const char *playback_pview_path_get(void);
file_type playback_pview_type_get(void);
int playback_media_total_get(void);
void playback_media_total_set(int total);
const file_info *playback_media_info_get(void);

int playback_media_top_get(void);
void playback_media_top_set(int val);

#endif /* _LAYOUT_PLAYBACK_H */