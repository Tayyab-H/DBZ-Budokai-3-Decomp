#include "character_animation_state.h"
#include "character_auxiliary_resources.h"
#include "character_render_component_requests.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"
#include <stdint.h>
typedef struct CharacterRenderHeightQuery {
 uint32_t character_address;
 uint32_t reserved_word;
 int16_t selector;
 uint16_t selector_padding;
 float response;
} CharacterRenderHeightQuery;
extern void mark_character_auxiliary_resources_active(CharacterAuxiliaryResourceSet *);
extern void FUN_001d8cd0(void *);
extern void clear_all_character_pair_links(void);
extern void prepare_dual_context_records(uint32_t);
extern float query_collision_height(float, float, void *);
extern void run_character_main_task(tcb_record *);
extern void run_character_pre_execution_task(void *);
extern void run_character_post_execution_task(void *);
extern void update_character_render_scene(void *);
extern void update_character_scene_render_fades(void *);
extern const char g_character_main_task_name[];
extern const char g_character_pre_execution_task_name[];
extern const char g_character_post_execution_task_name[];
extern const char g_character_draw_task_name[];
extern const char g_character_shadow_draw_task_name[];
void initialize_character_render_records(void)
{
  uint8_t *base = (uint8_t *) g_render_data_base;
  uint8_t *first;
  uint8_t *record;
  int32_t count;
  int i = 0;
  int j;
  count = *((int32_t *) (base + 0x88d8));
  first = base + 0x830;
  if (i < count) {
  record = first;
  do {
    initialize_character_render_record_state(record, 0);
    release_unselected_character_render_contexts(record, -1);
    release_unselected_character_slot_requests(record, -1);
    count = *((int32_t *) (g_render_data_base + 0x88d8));
    ++i;
    record += 0x2020;
  } while (i < count);
  }
  record = first;
  for (j = 0; j < count; ++j, record += 0x2020)
  {
    CharacterRenderHeightQuery query;
    update_character_animation_heading(1.0f, record, 1);
    snapshot_character_animation_phase_values(record);
    build_character_animation_matrix(record, 0);
    apply_character_animation_constraint_transform(record, -1);
    snapshot_character_animation_cached_state(record);
    mark_character_auxiliary_resources_active(*((CharacterAuxiliaryResourceSet **) (record + 0xb84)));
    FUN_001d8cd0(record);
    query.character_address = (uint32_t) ((uintptr_t) record);
    query.reserved_word = 0;
    query.selector = -1;
    query_collision_height(*((float *) (record + 0x650)), *((float *) (record + 0x658)), &query);
    *((float *) (record + 0x1890)) = 1.0f - query.response;
    count = *((int32_t *) (g_render_data_base + 0x88d8));
  }

  clear_all_character_pair_links();
  reset_character_shot_control_runtime();
  register_tcb((uint32_t) ((uintptr_t) run_character_main_task), 0, 0x5000, 0x20, 0x40000002, g_character_main_task_name);
  register_tcb((uint32_t) ((uintptr_t) run_character_pre_execution_task), 0, 0x5100, 0x20, 0x40000002, g_character_pre_execution_task_name);
  register_tcb((uint32_t) ((uintptr_t) run_character_post_execution_task), 0, 0x5300, 0x20, 0x40000002, g_character_post_execution_task_name);
  register_tcb((uint32_t) ((uintptr_t) update_character_render_scene), 0, 0x3500, 0x20, 0x40000004, g_character_draw_task_name);
  register_tcb((uint32_t) ((uintptr_t) update_character_scene_render_fades), 0, 0x3580, 0x20, 0x40000004, g_character_shadow_draw_task_name);
  prepare_dual_context_records(2);
}

