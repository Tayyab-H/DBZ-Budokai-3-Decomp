#include "m2c_prelude.h"

typedef struct ProjectionScaleOutput ProjectionScaleOutput;
typedef struct ViewTransformRecord ViewTransformRecord;
typedef struct {
  f32 extent;
  f32 parameter;
  f32 near_depth;
} ProjectionInputs;

void FUN_00131d00(void *, s32, f32, f32);
typedef struct Obj_0029DB00_a0 Obj_0029DB00_a0;
void FUN_0029db00(Obj_0029DB00_a0 *, f32);
void FUN_0029dd30(void *, f32);
void compute_projection_scale_and_apply_view(ProjectionScaleOutput *, ViewTransformRecord *, f32);
void configure_view_projection_state(void *, f32, f32);
void fill_default_view_projection_parameters(void *);
void initialize_identity_matrix(void *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void save_vu_matrix_and_load_optional(const void *);
void set_vu_matrix_translation_xyz(f32, f32, f32);
void transform_four_vectors_with_two_global_matrices(const void *);
extern f32 D_00455924[][7];
extern f32 D_00455928[];
extern s32 D_004E6560[];
extern s32 D_005AB7F0[];
extern u8 D_005AB800[];
extern u8 D_005AB840[];

s32 FUN_002a2730(void *arg0, u8 *arg1)
{
  union { ProjectionInputs inputs; u128 align; } scratch;
  s32 object = D_005AB7F0[0];
  s8 *context = (s8 *)D_004E6560;
  s32 mode = *(s8 *)(context + 0x2AEF0);
  f32 *command = *(f32 **)(arg1 + 0x2C);
  scratch.inputs.extent = command[1];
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
  FUN_0029dd30((void *)(u32)object, 1.0f);
  set_vu_matrix_translation_xyz(0.0f, 0.0f, D_00455928[mode * 7]);
  FUN_0029db00((Obj_0029DB00_a0 *)(u32)object, 1.0f);
  pop_vu_register_states(1);
  return 3;
}
