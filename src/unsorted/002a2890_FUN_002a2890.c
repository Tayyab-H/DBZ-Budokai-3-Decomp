#include "m2c_prelude.h"

typedef struct ProjectionScaleOutput ProjectionScaleOutput;
typedef struct ViewTransformRecord ViewTransformRecord;
typedef struct Obj_0029DB00_a0 Obj_0029DB00_a0;
typedef struct {
  f32 extent;
  f32 parameter;
  f32 near_depth;
} ProjectionInputs;
typedef s32 (*ProjectionStep)(void *, u8 *);

extern void FUN_00131d00(void *, s32, f32, f32);
extern void FUN_0029db00(Obj_0029DB00_a0 *, f32);
extern f32 FUN_002b06a0(void);
extern s32 FUN_002a2730(void *, u8 *);
extern void compute_projection_scale_and_apply_view(ProjectionScaleOutput *, ViewTransformRecord *, f32);
extern void configure_view_projection_state(void *, f32, f32);
extern void fill_default_view_projection_parameters(void *);
extern void initialize_identity_matrix(void *);
extern void mask_and_set_render_feature_flags(s32, s32);
extern s32 pop_vu_register_states(u32);
extern s32 push_vu_register_state(const void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void set_vu_matrix_translation_xyz(f32, f32, f32);
extern void set_weighted_vec4_state(void *);
extern void transform_four_vectors_with_two_global_matrices(const void *);

extern f32 D_00455924[][7];
extern f32 D_00455928[];
extern s32 D_004E6560[];
extern s32 D_005AB7F0[];
extern u8 D_005AB800[];
extern u8 D_005AB840[];
extern f32 D_005AB8C8[];
extern f32 D_005AB8CC[];

s32 FUN_002a2890(u8 *arg0, u8 *arg1)
{
  union { ProjectionInputs inputs; u128 align; } scratch;
  union { f32 lane[4]; u128 align; } weight;
  s32 object;
  f32 extent, fraction, step, timer;
  s32 mode;
  s8 *context;

  object = D_005AB7F0[0];
  extent = (*(const f32 **)(arg1 + 0x2c))[1];
  fraction = D_005AB8CC[0] / D_005AB8C8[0];
  step = FUN_002b06a0();
  timer = D_005AB8CC[0] + step;
  D_005AB8CC[0] = timer;
  if (!(timer < D_005AB8C8[0])) {
    *(ProjectionStep *)(arg0 + 0x10) = FUN_002a2730;
  }

  context = (s8 *)D_004E6560;
  mode = *(s8 *)(context + 0x2aef0);
  scratch.inputs.extent = extent;
  scratch.inputs.parameter = D_00455924[mode][0];
  scratch.inputs.near_depth = D_00455928[mode * 7];

  save_vu_matrix_and_load_optional(0);
  compute_projection_scale_and_apply_view((ProjectionScaleOutput *)D_005AB840,
                                           (ViewTransformRecord *)D_005AB800, 480.0f);
  fill_default_view_projection_parameters(D_005AB840);
  FUN_00131d00(D_005AB840, 0, scratch.inputs.extent, scratch.inputs.parameter);
  configure_view_projection_state(D_005AB840, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(0);
  /* VU0 macro code */
  asm volatile {
    vmove.xyzw vf28, vf24
    vmove.xyzw vf29, vf25
    vmove.xyzw vf30, vf26
    vmove.xyzw vf31, vf27
  }
  push_vu_register_state(0);
  initialize_identity_matrix(0);
  set_vu_matrix_translation_xyz(0.0f, 0.0f, D_00455928[mode * 7]);
  weight.lane[0] = 0.0f;
  weight.lane[1] = 0.0f;
  weight.lane[2] = 0.0f;
  weight.lane[3] = 1.0f - fraction;
  if (!(weight.lane[3] <= 0.0f)) {
    set_weighted_vec4_state(weight.lane);
    mask_and_set_render_feature_flags(-1, 2);
  }
  FUN_0029db00((Obj_0029DB00_a0 *)(u32)object, 1.0f);
  set_weighted_vec4_state(0);
  mask_and_set_render_feature_flags(-3, 0);
  pop_vu_register_states(1);
  return 3;
}
