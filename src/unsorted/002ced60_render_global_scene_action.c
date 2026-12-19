#include "m2c_prelude.h"
#include "render_global_scene_action.h"
#include "scene_render_support.h"
#include "render_angle_scale.h"
#include "character_component_state.h"
#include "resource_translation_context.h"
#include "motion_object.h"
#include "render_context_slot.h"
#include "render_state_helpers.h"
#include "transform_record_pool.h"
#include <stdint.h>

typedef struct GlobalSceneActionArguments {
 uint8_t opaque[0x4c];
 uint32_t resource_address;
 uint32_t unknown[2];
 uint32_t zero_58;
 uint8_t padding[0x34];
} GlobalSceneActionArguments;
extern uint32_t D_0051CD00[];
extern uint32_t D_00470238;
extern uint32_t D_00470570;
extern float D_0046FD80;
extern void save_vu_matrix_and_load_optional(const void *);
extern void set_render_control_flag_0x80(uint32_t);
extern void write_render_scaled_basis(const void *, const void *, const void *);
extern void set_render_context_mode(int32_t);
extern void FUN_001f3df0(void *);
extern void FUN_001f3d80(void *);
extern void set_global_float_quad(float,float,float,float);
extern void FUN_001f9df0(void);

void render_global_scene_action(CallbackRecord *record)
{
  union { u128 aligned[2]; TransformSelectionQuery fields; } query;
  union { u128 aligned[8]; uint8_t bytes[0x80]; } vectors;
  union { u128 aligned; MotionVector4 vector; } saved_row;
  union { SceneRenderStateSource source; uint8_t stock_frame[0x90]; } arguments;
  uint32_t *resource;
  int32_t slot;
  uint32_t optional_context;
  uint32_t effect;
  float value;
  float new_var;
  float scale;
  register void *save;
  register void *destination;
  optional_context = *((uint32_t *) (D_0051CD00[0] + 0x1c));
  if (optional_context)
  {
    D_00470238 = 0;
    set_resource_translation_context((const void *)(uintptr_t)optional_context, 0x02001000u);
  }
  resource = *((uint32_t **) (record->word_10 + 8));
  set_render_control_flag_0x80(0);
  scale = (query.fields.distance_bias = 2.0f);
  query.fields.unknown_14 = scale * scale;
  save_vu_matrix_and_load_optional(*((void **) ((*resource) + 0x408)));
  save = &saved_row;
  /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(save)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
  {
    void *dst = &query.fields.position;
    void *src = &saved_row;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  build_transform_scene_matrix_vectors(vectors.bytes, &query.fields, 0x100);
  set_render_context_mode(1);
  write_render_scaled_basis(vectors.bytes, vectors.bytes + 0x40, (vectors.bytes + 0x40) + 0x30);
  slot = 0;
  goto test_slot;
  do
  {
    update_render_context_slot(slot, 1, vectors.bytes + (slot * 0x10u), (vectors.bytes + 0x40) + (slot * 0x10u));
    ++slot;
    test_slot:
    ;

    ;
  }
  while (slot < 4);
  effect = *((uint32_t *) (D_00470570 + 0x264));
  if (effect == 0)
  {
    value = D_0046FD80;
  }
  else
  {
    new_var = scale_angle_by_distance((const float *)&saved_row.vector, (const float *)(uintptr_t)effect, *((float *) (effect + 0x34)));
    value = new_var;
  }
  D_0046FD80 = value;
  FUN_001f3df0(record);
  prepare_resource_transform_matrix((const void *)(uintptr_t)*resource);
  set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
  update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
  update_render_value_pair_a(1, 0x42);
  (void)process_resource_transform_object((const void *)(uintptr_t)*resource);
  update_render_value_pair_a(1, 0x44);
  update_render_state_words(0, 0x20000000, 0, 0, 0);
  FUN_001f3d80(record);
  set_global_float_quad(0.0f, 0.0f, 0.0f, 1.0f);
  update_render_state_words(0x03c00000, 0, 0, 0x00400000, 0);
  update_render_state_words(0x700, 0, 0, 0x200, 0);
  update_render_state_words(0x10000000, 0, 0, 0x10000000, 0);
  (void)process_resource_transform_object((const void *)(uintptr_t)*resource);
  update_render_state_words(0, 0x03c00000, 0, 0, 0);
  update_render_state_words(0, 0x700, 0, 0, 0);
  update_render_state_words(0, 0x10000000, 0, 0, 0);
  set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
  arguments.source.word_4c = *resource;
  arguments.source.word_58 = 0;
  render_scene_resource_with_callback(allocate_scene_render_state_record(&arguments.source), FUN_001f9df0);
  set_render_control_flag_0x80(1);
}
