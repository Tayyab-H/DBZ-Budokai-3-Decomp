#ifndef DBZ3_SCENE_EFFECT_CONTEXT_UPDATE_H
#define DBZ3_SCENE_EFFECT_CONTEXT_UPDATE_H

#include "scene_effect_track_state.h"
#include "scene_runtime_mode_state.h"

void tick_scene_effect_render_context(void *update_wrapper);
void tick_scene_effect_render_context_without_timer(void *update_wrapper);
void tick_scene_effect_transition_context(void *update_wrapper);
void tick_scene_effect_selection_state(void *update_wrapper);
void tick_scene_effect_variant_transition_context(void *update_wrapper);
void tick_scene_effect_resource_wait_context(void *update_wrapper);
void cleanup_scene_effect_resource_task(void);
void begin_scene_effect_resource_sequence(uint8_t selected_slot);
void queue_scene_effect_resource_pair(void);
void clear_scene_effect_record_and_run_cleanup_hooks(void);
void run_scene_effect_runtime_cleanup_hooks(void);
void dispatch_scene_runtime_mode(void);
void prepare_then_dispatch_scene_runtime_mode(void);
void dispatch_secondary_scene_runtime_mode(void);
void tick_scene_runtime_mode_state(SceneRuntimeModeTask *task);
void transition_scene_runtime_mode_back_to_tick(SceneRuntimeModeTask *task);
int32_t get_scene_runtime_mode(void);
void clear_scene_runtime_mode_task(void);
void set_scene_runtime_mode_selection(int32_t selection);
void cleanup_scene_runtime_mode_task(void);
void finish_scene_runtime_mode_resource_loads(SceneRuntimeModeTask *task);
void start_scene_runtime_mode_task(uint32_t priority,
                                   int32_t third_resource_variant,
                                   uint32_t translation_base);
void update_scene_runtime_mode_rendering(void);

#endif
