#ifndef DBZ3_SCENE_EFFECT_RENDER_NODE_SETUP_H
#define DBZ3_SCENE_EFFECT_RENDER_NODE_SETUP_H

#include <stdint.h>

#include "scene_effect_track_state.h"

#ifndef DBZ3_ADDR_SCENE_EFFECT_NODE_SETUP_RESET_WORD
#define DBZ3_ADDR_SCENE_EFFECT_NODE_SETUP_RESET_WORD 0x00470238u
#endif

void initialize_scene_effect_render_nodes(SceneEffectRenderContext *context);

#endif
