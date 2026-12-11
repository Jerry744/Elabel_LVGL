#ifndef UI_TODO_STATUS_H
#define UI_TODO_STATUS_H

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Called with the GUI lock held on the shared Todo screen. */
bool ui_todo_status_set(lv_obj_t *screen, bool server_connected, bool sleeping);

#ifdef __cplusplus
}
#endif

#endif
