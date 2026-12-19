#include "m2c_prelude.h"
typedef struct Obj_0029DB00_a0 Obj_0029DB00_a0;
typedef struct tcb_record tcb_record;
typedef struct Obj_002B61E0_a0_30 Obj_002B61E0_a0_30;

/* 0xec bytes; used by 1 functions; e.g. arg:002B61E0:arg0>0x30 */
typedef struct ViewTransformRecord {
    f32 source_vector[4];
    f32 vector_operand_10[4];
    f32 orientation[4];
    f32 orientation_angle;
    f32 vertical_fov_radians;
    u32 flags;
    u32 unknown_3c;
} ViewTransformRecord;

typedef struct ProjectionScaleOutput {
    u8 unknown_00_to_3b[0x3c];
    f32 vertical_scale;
} ProjectionScaleOutput;

typedef union CameraProjectionParameters {
    f32 parameters[24];
    ProjectionScaleOutput scale;
} CameraProjectionParameters;

struct Obj_002B61E0_a0_30 {
    Obj_0029DB00_a0 * unk_0; /* 0x0 */
    u8 pad_4[0x0c];
    ViewTransformRecord view;
    CameraProjectionParameters projection;
    u16 unk_B0; /* 0xb0 */
    u16 unk_B2; /* 0xb2 */
    s16 unk_B4; /* 0xb4 */
    u8 pad_B6[0x6];
    f32 unk_BC; /* 0xbc */
    f32 unk_C0; /* 0xc0 */
    f32 unk_C4; /* 0xc4 */
    f32 unk_C8; /* 0xc8 */
    f32 unk_CC; /* 0xcc */
    f32 unk_D0; /* 0xd0 */
    s32 unk_D4; /* 0xd4 */
    s32 unk_D8; /* 0xd8 */
    s32 unk_DC; /* 0xdc */
    f32 unk_E0; /* 0xe0 */
    f32 unk_E4; /* 0xe4 */
    f32 unk_E8; /* 0xe8 */
};
typedef char dbz_size_check_Obj_002B61E0_a0_30[1 - 2 * (sizeof(Obj_002B61E0_a0_30) != 0xec)];


/* Warning: missing "jr $ra" in last block of FUN_002b61e0 (.L002B6BB8). */

void FUN_0012ec10(s32, s32, const char *, ...);
void FUN_00131d00(f32 *, s32, f32, f32);
M2C_UNK FUN_0013b500();
M2C_UNK FUN_0013b750();
void FUN_0029db00(Obj_0029DB00_a0 *, f32);
void FUN_0029dd30(Obj_0029DB00_a0 *, f32);
void compose_vu_translation_from_three_axes(f32, f32, f32);
void compute_projection_scale_and_apply_view(ProjectionScaleOutput *, ViewTransformRecord *, f32);
void fill_default_view_projection_parameters(f32 *);
void configure_view_projection_state(void *, f32, f32);
s32 pop_vu_register_states(u32);
extern const f32 D_003F0800[];
M2C_UNK initialize_identity_matrix();
M2C_UNK initialize_shared_render_vector_state();
M2C_UNK mask_and_set_render_feature_flags();
s32 push_vu_register_state(const void *);
M2C_UNK rotate_loaded_vu_matrix_pair_about_y();
void scale_active_vu_matrix_xyz_from_scalars(f32, f32, f32);
f32 scale_angle_by_distance(const f32 *, const f32 *, f32);
typedef struct WeightedVecState { f32 unk_0, unk_4, unk_8, unk_C; } WeightedVecState;
typedef union CameraTint { WeightedVecState fields; f32 channel[4]; } CameraTint;
void set_weighted_vec4_state(WeightedVecState *);
void transform_four_vectors_with_two_global_matrices(const f32 *);
void update_derived_render_direction(const f32 *);
extern f32 D_004580B0[];
extern f32 D_004580B4[];
extern f32 D_004580B8[];
extern f32 D_004580BC[];
extern s32 D_004580C0[];
extern s32 D_004580C4[];
extern s32 D_004580C8[];
extern f32 D_00458A50[];
extern f32 D_00458A54[];
extern f32 D_00458A58[];
extern f32 D_00458A5C[];
extern s32 D_00458A60[];
extern s32 D_00458A64[];
extern s32 D_00458A68[];
extern const char D_0046EC28[];
extern const char D_0046EC40[];
extern const char D_0046EC60[];
extern const char D_0046EC80[];
extern const char D_0046ECA0[];
extern const char D_0046ECC0[];
extern const char D_0046ECE0[];
extern const char D_0046ED00[];
extern f32 D_0046FD80;
extern u8 *D_004702A4;
extern f32 D_004703BC;

void FUN_002b61e0(tcb_record *record)
{
  typedef union { f32 v[4]; u128 alignment; } AlignedRenderVec;
  AlignedRenderVec position, origin;
  f32 view_projection[24];
  AlignedRenderVec direction;
  CameraTint transition_tint, fade_tint;
  Obj_002B61E0_a0_30 *temp_s1;
  s32 spEC;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f1_3;
  f32 temp_f3;
  f32 temp_f3_2;
  f32 temp_f3_3;
  f32 temp_f3_4;
  float new_var4;
  f32 var_f12;
  f32 var_f1;
  s16 temp_a1;
  Obj_002B61E0_a0_30 *new_var3;
  s32 var_a0;
  s32 var_v0;
  u16 temp_v1;
  f32 *a;
  temp_s1 = (Obj_002B61E0_a0_30 *) *(u8 **)((u8 *)record + 0x30);
  temp_f3 = temp_s1->unk_C0;
  spEC = temp_s1->unk_B2 & 1;
  if (temp_f3 != 0.0f)
  {
    temp_f0 = temp_f3 - (0.125f * D_004703BC);
    new_var3 = temp_s1;
    new_var3->unk_C0 = temp_f0;
    if (temp_f0 < 0.0f)
    {
      new_var3->unk_C0 = 0.0f;
    }
  }
  temp_v1 = temp_s1->unk_B0;
  if (temp_v1 == 3)
    temp_s1->unk_BC = 0.0f;
  else if (temp_v1 == 2)
  {
    temp_f3_2 = temp_s1->unk_BC;
    if (!(temp_f3_2 <= 0.0f))
    {
      temp_f0_2 = temp_f3_2 - (2.0f * D_004703BC);
      temp_s1->unk_BC = temp_f0_2;
      if (temp_f0_2 < 0.0f)
        temp_s1->unk_BC = 0.0f;
    }
  }
  else if (temp_v1 == 4)
  {
    temp_f3_3 = temp_s1->unk_BC;
    if (temp_f3_3 < 20.0f)
    {
      temp_f0_3 = temp_f3_3 + (2.0f * D_004703BC);
      temp_s1->unk_BC = temp_f0_3;
      if (!(temp_f0_3 <= 20.0f))
        temp_s1->unk_BC = 20.0f;
    }
  }

  var_a0 = 0;
  if (D_004702A4 == 0)
    var_v0 = 0;
  else
    var_v0 = D_004702A4[0x101] & 0x10;
  if (var_v0 != 0)
  {
    if ((spEC & 0xFFFF) != 0)
      var_a0 = 1;
  }
  else
  {
    if (D_004702A4 == 0)
      var_v0 = 0;
    else
      var_v0 = D_004702A4[0x101] & 1;
    if (var_v0 != 0 && (spEC & 0xFFFF) == 0)
      var_a0 = 1;
  }
  if (var_a0 != 0)
  {
    s32 button;
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x4F];
    if (button != 0)
    {
      temp_s1->unk_C4 += 0.2f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x50];
    if (button != 0)
    {
      temp_s1->unk_C4 -= 0.2f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x52];
    if (button != 0)
    {
      temp_s1->unk_C8 += 0.2f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x51];
    if (button != 0)
    {
      temp_s1->unk_C8 -= 0.2f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x49];
    if (button != 0)
    {
      temp_s1->unk_CC += 1.0f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x4C];
    if (button != 0)
    {
      temp_s1->unk_CC -= 1.0f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x4B];
    if (button != 0)
    {
      temp_s1->unk_D0 += 0.01f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x4E];
    if (button != 0)
    {
      temp_s1->unk_D0 -= 0.01f;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x5A];
    if (button != 0)
    {
      temp_s1->unk_D4 += 0x10F;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x60];
    if (button != 0)
    {
      temp_s1->unk_D4 -= 0x10F;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x5C];
    if (button != 0)
    {
      temp_s1->unk_D8 += 0x10F;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x5E];
    if (button != 0)
    {
      temp_s1->unk_D8 -= 0x10F;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x5F];
    if (button != 0)
    {
      temp_s1->unk_DC += 0x10F;
      goto save_camera_values;
    }
    if (D_004702A4 == 0)
      button = 0;
    else
      button = D_004702A4[0x61];
    if (button != 0)
    {
      temp_s1->unk_DC -= 0x10F;
    }
  save_camera_values:
    temp_s1->unk_D4 = (u16)temp_s1->unk_D4;
    temp_f0_4 = (f32) (((u16)spEC << 5) + 3);
    temp_s1->unk_D8 = (u16)temp_s1->unk_D8;
    temp_s1->unk_DC = (u16)temp_s1->unk_DC;
    FUN_0012ec10((s32)temp_f0_4, 5, D_0046EC28);
    FUN_0012ec10((s32)temp_f0_4, 6, D_0046EC40, temp_s1->unk_C4);
    FUN_0012ec10((s32)temp_f0_4, 7, D_0046EC60, temp_s1->unk_C8);
    FUN_0012ec10((s32)temp_f0_4, 8, D_0046EC80, temp_s1->unk_CC);
    FUN_0012ec10((s32)temp_f0_4, 9, D_0046ECA0, temp_s1->unk_D0);
    FUN_0012ec10((s32)temp_f0_4, 10, D_0046ECC0, (u32)temp_s1->unk_D4);
    FUN_0012ec10((s32)temp_f0_4, 11, D_0046ECE0, (u32)temp_s1->unk_D8);
    FUN_0012ec10((s32)temp_f0_4, 12, D_0046ED00, (u32)temp_s1->unk_DC);
    temp_a1 = temp_s1->unk_B4;
    if (temp_a1 >= 0)
    {
      s32 slot_offset = (spEC & 0xFFFF) * 28;
      *((f32 *) (slot_offset + (((u8 *) D_004580B0) + temp_a1 * 56))) = temp_s1->unk_C4;
      *((f32 *) (slot_offset + (((u8 *) D_004580B4) + temp_s1->unk_B4 * 56))) = temp_s1->unk_C8;
      *((f32 *) (slot_offset + (((u8 *) D_004580B8) + temp_s1->unk_B4 * 56))) = temp_s1->unk_CC;
      *((f32 *) (slot_offset + (((u8 *) D_004580BC) + temp_s1->unk_B4 * 56))) = temp_s1->unk_D0;
      *((s32 *) (slot_offset + (((u8 *) D_004580C0) + temp_s1->unk_B4 * 56))) = (u16)temp_s1->unk_D4;
      *((s32 *) (slot_offset + (((u8 *) D_004580C4) + temp_s1->unk_B4 * 56))) = (u16)temp_s1->unk_D8;
      *((s32 *) (slot_offset + (((u8 *) D_004580C8) + temp_s1->unk_B4 * 56))) = (u16)temp_s1->unk_DC;
    }
    else
    {
      s32 slot_offset = (spEC & 0xFFFF) * 28;
      *((f32 *) (slot_offset + ((u8 *) D_00458A50))) = temp_s1->unk_C4;
      *((f32 *) (slot_offset + ((u8 *) D_00458A54))) = temp_s1->unk_C8;
      *((f32 *) (slot_offset + ((u8 *) D_00458A58))) = temp_s1->unk_CC;
      *((f32 *) (slot_offset + ((u8 *) D_00458A5C))) = temp_s1->unk_D0;
      *((s32 *) (slot_offset + ((u8 *) D_00458A60))) = (u16)temp_s1->unk_D4;
      *((s32 *) (slot_offset + ((u8 *) D_00458A64))) = (u16)temp_s1->unk_D8;
      *((s32 *) (slot_offset + ((u8 *) D_00458A68))) = (u16)temp_s1->unk_DC;
    }
  }
  push_vu_register_state(0);
  initialize_identity_matrix(0);
  FUN_00131d00(temp_s1->projection.parameters, 0, 0.0f, 0.0f);
  compute_projection_scale_and_apply_view(&temp_s1->projection.scale, &temp_s1->view, 480.0f);
  transform_four_vectors_with_two_global_matrices(0);
  compose_vu_translation_from_three_axes(temp_s1->unk_C4, temp_s1->unk_C8, temp_s1->unk_CC);
  if (spEC != 0)
  {
    var_f12 = temp_s1->unk_BC;
  }
  else
  {
    var_f12 = -temp_s1->unk_BC;
  }
  compose_vu_translation_from_three_axes(var_f12, 0.0f, 0.0f);
  scale_active_vu_matrix_xyz_from_scalars(temp_s1->unk_D0, temp_s1->unk_D0, temp_s1->unk_D0);
  FUN_0013b500(temp_s1->unk_D4);
  FUN_0013b750(temp_s1->unk_DC);
  rotate_loaded_vu_matrix_pair_about_y(temp_s1->unk_D8);
  initialize_shared_render_vector_state();
  direction.v[2] = 1.0f;
  direction.v[3] = 1.0f;
  direction.v[0] = 0.0f;
  direction.v[1] = 0.0f;
  update_derived_render_direction(direction.v);
  position.v[0] = temp_s1->unk_C4;
  position.v[1] = temp_s1->unk_C8;
  position.v[2] = temp_s1->unk_CC;
  position.v[3] = 1.0f;
  origin.v[3] = 1.0f;
  origin.v[0] = 0.0f;
  origin.v[1] = 0.0f;
  origin.v[2] = 0.0f;
  D_0046FD80 = scale_angle_by_distance(position.v, origin.v, 0.7853982f);
  mask_and_set_render_feature_flags(-1, 4);
  FUN_0029dd30(temp_s1->unk_0, 1.0f);
  var_f1 = temp_s1->unk_C0;
  if (var_f1 != 0.0f)
  {
    var_f1 = (var_f1 <= 1.0f) ? var_f1 : (2.0f - var_f1);
    {
      a = &transition_tint.channel[3];
      transition_tint.channel[0] = 1.0f;
      transition_tint.channel[1] = 1.0f;
      transition_tint.channel[2] = 1.0f;
      if (!((*a = var_f1) <= 0.0f))
      {
        set_weighted_vec4_state(&transition_tint.fields);
        mask_and_set_render_feature_flags(-1, 2);
      }
    }
  }
  else
  {
    temp_f3_4 = temp_s1->unk_E8;
    if (temp_f3_4 != (new_var4 = 0.0f))
    {
      temp_s1->unk_E0 += temp_f3_4 * D_004703BC;
      if (!(temp_s1->unk_E8 <= 0.0f))
      {
        temp_f1 = temp_s1->unk_E4;
        if (!(temp_s1->unk_E0 <= temp_f1))
        {
          temp_s1->unk_E0 = temp_f1;
          temp_s1->unk_E8 = 0.0f;
        }
      }
      else
      {
        temp_f1_2 = temp_s1->unk_E4;
        if (temp_s1->unk_E0 < temp_f1_2)
        {
          temp_s1->unk_E0 = temp_f1_2;
          temp_s1->unk_E8 = 0.0f;
        }
      }
    }
    temp_f1_3 = 1.0f - temp_s1->unk_E0;
    {
      a = &fade_tint.channel[3];
      fade_tint.channel[0] = 0.0f;
      fade_tint.channel[1] = 0.0f;
      fade_tint.channel[2] = 0.0f;
      if (!((*a = temp_f1_3) <= 0.0f))
      {
        set_weighted_vec4_state(&fade_tint.fields);
        mask_and_set_render_feature_flags(-1, 2);
      }
    }
  }
  FUN_0029db00(temp_s1->unk_0, 1.0f);
  set_weighted_vec4_state(0);
  mask_and_set_render_feature_flags(-3, 0);
  initialize_shared_render_vector_state();
  fill_default_view_projection_parameters(view_projection);
  configure_view_projection_state(view_projection, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(D_003F0800);
  pop_vu_register_states(1);
}


















