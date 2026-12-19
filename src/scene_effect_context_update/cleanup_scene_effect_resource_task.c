/* Behavior reconstruction of the per-frame scene effect render context. */
#include "scene_effect_context_update.h"

#include <stdint.h>
#include <string.h>

#include "gs_display_mode.h"
#include "audio_routes.h"
#include "fade_expiry.h"
#include "format_dispatch_registry.h"
#include "render_record_queue.h"
#include "render_node_graph.h"
#include "render_state_helpers.h"
#include "render_state_stack.h"
#include "resource_translation_context.h"
#include "scene_audio_route_defaults.h"
#include "scene_effect_render_node_setup.h"
#include "scene_runtime_mode_state.h"
#include "tcb_scheduler.h"

extern void apply_scene_effect_track_state(SceneEffectRenderContext *context);
extern int32_t FUN_0012d9f0(uint32_t audio_route_index);
extern uint32_t advance_pseudorandom_state(int32_t step_count);
extern void FUN_002c0490(uint32_t scene_object, uint32_t selection);
void tick_scene_effect_selection_state(void *update_wrapper);
extern void set_audio_route_gain(float gain, int route_index);
extern void set_audio_route_state(int route_index, char state);
extern void FUN_00143f20(float value, int32_t arg1, int32_t arg2);
extern void FUN_00143d60(int32_t arg0, int32_t arg1,
                         int32_t notification, int32_t arg3);
extern void queue_zbuf_register_update(uint32_t context_selector,
                                       uint32_t update_mask);
extern void FUN_001f0830(int32_t fade_type, int32_t arg1);
extern void FUN_001f0810(int32_t duration, int32_t arg1);
extern void FUN_002b5fd0(uint64_t mask, uint32_t arg1);
extern void FUN_00229800(uint32_t track_record, void *output, int32_t index);
extern void FUN_002c0470(uint32_t scene_object, void *transform);
extern RenderRecordNode *FUN_0022d670(int32_t pool, uint32_t template_id);
extern RenderRecordNode *FUN_0022d860(int32_t pool, uint32_t template_id);
extern void begin_fade_decrement_with_callbacks(int32_t fade_mode,
                                                 void *completion,
                                                 void *per_frame);
extern void FUN_0012d900(int32_t route_index);
extern void release_file_request(void *request_owner, int32_t release_option);
extern void FUN_0022e0b0(uint32_t payload);
extern void dispatch_amb_resource_entries(void *resource_header);
extern void FUN_0022db30(int32_t mode);
extern void FUN_0022d0e0(RenderRecordNode *node, int32_t state);
extern void FUN_002c04b0(uint32_t scene_object);
extern void release_pool_block(void *block);
extern void FUN_002b5ef0(void);
extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                 const char *source_name, uint32_t source_tag);
extern void *queue_file_read_by_id(uint32_t file_id, void *destination,
                                   int work_option);
extern uint32_t FUN_002c0630(uint32_t template_id, uint32_t option,
                             uint32_t fallback);
extern void set_global_flag_004705F8(void);
extern void FUN_002e8720(void);
extern void FUN_002b6140(void);
extern void FUN_00308830(void);
extern void FUN_00309af0(void);
extern void FUN_0030ae60(void);
extern void FUN_00308860(void);
extern void FUN_00309b20(void);
extern void FUN_0030ae90(void);
extern void FUN_003105b0(void);
extern void FUN_00308980(void);
extern void FUN_00309cd0(void);
extern void FUN_0030b020(void);
extern void FUN_00308a10(void);
extern void FUN_00309d60(void);
extern void FUN_0030b0b0(void);
extern void FUN_002d20e0(void);
extern void FUN_002d1f20(SceneRuntimeModeTask *task);
extern uint32_t query_render_animation_mask(void *animation, float frame);
extern volatile uint32_t g_scene_effect_shared_record_0047092C;
/* Target bytes at 0x00470158 are keys 0x1095 and 0x1096. */
extern volatile uint64_t g_scene_audio_resource_key_pair_00470158;
extern volatile float g_scene_audio_route_gain_004e0618;

void tick_scene_effect_render_context(void *update_wrapper);


/* Target 0x002D0B60; the persistent callback omits the timer/fade tail. */
void tick_scene_effect_render_context_without_timer(void *update_wrapper);


/* Target 0x002D12B0; advances the timed scene transition into its state task. */
void tick_scene_effect_transition_context(void *update_wrapper);


/* Target 0x002D0C90; drives the selector and transition state machine. */
void tick_scene_effect_selection_state(void *update_wrapper);


/* Target 0x002D14C0; selects the next scene variant when its timer expires. */
void tick_scene_effect_variant_transition_context(void *update_wrapper);


/* Target 0x002D1770; waits for scene resources, then builds the first state. */
void tick_scene_effect_resource_wait_context(void *update_wrapper);


/* Target 0x002D1980; retires the scene resource task and its node graph. */
typedef struct CleanupTask {
  uint32_t pad_00[2];
  uint32_t *task_08;
} CleanupTask;

typedef struct CleanupContext {
  void *track_owner;
  void *resource_header;
  RenderRecordNode *nodes[10];
  uint32_t scene_object_30;
  uint32_t pad_34[3];
  int32_t audio_route_index_40;
} CleanupContext;

extern CleanupTask *D_0047092C;

void cleanup_scene_effect_resource_task(void)
{
  CleanupTask *record = D_0047092C;
  CleanupContext *context = (CleanupContext *) record->task_08[0x30 / 4];
  if (context->audio_route_index_40 >= 0)
  {
    FUN_0012d900(context->audio_route_index_40);
  }
  if (record->task_08 != 0)
  {
    RenderRecordNode *nodes[10] = {0};
    int32_t index;
    nodes[0] = context->nodes[0];
    nodes[1] = context->nodes[1];
    nodes[2] = context->nodes[2];
    nodes[3] = context->nodes[3];
    nodes[4] = context->nodes[4];
    nodes[5] = context->nodes[5];
    nodes[6] = context->nodes[6];
    nodes[7] = context->nodes[7];
    nodes[8] = context->nodes[8];
    nodes[9] = context->nodes[9];
    for (index = 0; index < 10; ++index)
    {
      if (nodes[index] != 0)
      {
        FUN_0022d0e0(nodes[index], 1);
      }
    }
    FUN_002c04b0(context->scene_object_30);
    if (context->track_owner != 0)
    {
      release_pool_block(context->track_owner);
    }
    if (context->resource_header != 0)
    {
      release_pool_block(context->resource_header);
    }
    release_pool_block(context);
    retire_tcb_record(record->task_08);
  }
  release_pool_block(record);
  D_0047092C = 0;
  FUN_002b5ef0();
}













/* Target 0x002D1AE0; registers the resource waiter and initializes its state. */
void begin_scene_effect_resource_sequence(uint8_t selected_slot);


/* Target 0x002D1BB0; queues the two files consumed by the scene waiter. */
void queue_scene_effect_resource_pair(void);


/* Target 0x002D1C20; helper identities are unresolved. */
void run_scene_effect_runtime_cleanup_hooks(void);


/* Target 0x002D1970; the task clears the shared record before tail-calling. */
void clear_scene_effect_record_and_run_cleanup_hooks(void);


/* Target 0x002D1C50; meanings of the three dispatch modes are unresolved. */
void dispatch_scene_runtime_mode(void);


/* Target 0x002D1CC0; mode semantics and helper identities are unresolved. */
void prepare_then_dispatch_scene_runtime_mode(void);


/* Target 0x002D1D40; the shared mode's meaning is unresolved. */
void dispatch_secondary_scene_runtime_mode(void);


/* Target 0x002D1DB0; helper and mode meanings remain provisional. */
void tick_scene_runtime_mode_state(SceneRuntimeModeTask *task);


/* Target 0x002D1F20; the +0x4C mode remains semantically unnamed. */
void transition_scene_runtime_mode_back_to_tick(SceneRuntimeModeTask *task);


/* Target 0x002D20D0; returns the shared scene runtime task's mode field. */
int32_t get_scene_runtime_mode(void);


/* Target 0x002D2360; clears the shared scene runtime task pointer. */
void clear_scene_runtime_mode_task(void);


/* Target 0x002D2370; advances selected modes and stores the selection value. */
void set_scene_runtime_mode_selection(int32_t selection);


/* Target 0x002D23D0; releases the task's three request owners and retires it. */
void cleanup_scene_runtime_mode_task(void);


/* Target 0x002D1FC0; waits for all three requests before dispatching blocks. */
void finish_scene_runtime_mode_resource_loads(SceneRuntimeModeTask *task);


/* Target 0x002D2440; registers the task and queues its three resource reads. */
void start_scene_runtime_mode_task(uint32_t priority,
                                   int32_t third_resource_variant,
                                   uint32_t translation_base);


/* Target 0x002D20E0; mode, resource-record, and atlas semantics are partial. */
void update_scene_runtime_mode_rendering(void);

