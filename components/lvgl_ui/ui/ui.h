#ifndef UI_H
#define UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

extern lv_obj_t *ui_scrHome;
extern lv_obj_t *ui_scrSystem;
extern lv_obj_t *ui_scrSettings;

void ui_init(void);

#ifdef __cplusplus
}
#endif

#endif
