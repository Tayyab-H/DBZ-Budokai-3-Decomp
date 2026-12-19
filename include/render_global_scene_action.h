#ifndef DBZ3_RENDER_GLOBAL_SCENE_ACTION_H
#define DBZ3_RENDER_GLOBAL_SCENE_ACTION_H

#include "callback_record_registry.h"

/* Target 0x002CED60, installed as the Global record's +0x14 callback. */
void render_global_scene_action(CallbackRecord *record);

#endif
