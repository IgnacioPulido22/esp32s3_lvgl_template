#ifndef __SCREENS_H__
#define __SCREENS_H__

#include "lvgl.h"

typedef enum {
    SCREEN_HOME = 0,
    SCREEN_MAIN = 0,
    SCREEN_SYSTEM,
    SCREEN_SETTINGS,
    SCREEN_MAX
} ui_screens_t;

#define SCREEN_REGISTER(name, scr, fn_name) \
    { name, &scr,                           \
      scr_##fn_name##_prepare,              \
      scr_##fn_name##_init,                 \
      scr_##fn_name##_uninit,               \
      scr_##fn_name##_step }

typedef void (*screen_cb_t)(void);

typedef struct {
    const char   *name;
    lv_obj_t    **screen;
    screen_cb_t   prepare;
    screen_cb_t   init;
    screen_cb_t   uninit;
    screen_cb_t   step;
} screen_config_t;

void          ui_screens_prepare(void);
void          ui_screens_step(void);
void          ui_screens_navigate(ui_screens_t target);
ui_screens_t  ui_screens_get_current(void);

#endif
