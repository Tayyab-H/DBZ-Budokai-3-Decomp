#include "m2c_prelude.h"
void FUN_0012fbb0(void);
void apply_motion_object_blend(void *, float, float);
void build_transform_scene_matrix_vectors(void *, void *, s32);
s128 copy_global_render_float_quad(s128 *);
void initialize_identity_matrix(void *);
void pop_vu_register_states(s32);
void prepare_resource_transform_matrix(void *);
void set_shared_render_control_value(s64);
s64 get_shared_render_control_value(void);
s32 process_resource_transform_object(const void *);
void set_global_float_quad(float, float, float, float);
const u32 *get_render_float_quad_source(void);
extern float D_0046FD80;
void push_vu_register_state(s32);
void set_render_context_mode(s32);
void set_resource_translation_context(u8 *, s32);
void update_render_context_slot(s32, s32, void *, void *);
s32 update_render_state_token_pair(s32, u32);
void update_render_state_words(s32,s32,s32,s32,s32);
s64 update_render_value_pair_a(s32,s64);
void write_render_scaled_basis(void *,void *,void *);
extern M2C_UNK D_004700E0;
extern s32 D_00470238;
extern f32 D_004708F8;
extern u8 D_005ABA80[];
extern u8 D_005BCE60[], D_005BCEA0[], D_005BCED0[];
s32 FUN_002ade10(u8 *arg0, u8 *arg1)
{
  float vec[5];
  s32 i;
  u8 *p;
  volatile unsigned int new_var3;
  s64 saved_render_control;
  u8 *q;
  u8 *matrix;
  volatile unsigned char new_var5;
  volatile unsigned char new_var;
  volatile unsigned int new_var4;
  /* The passes keep the slot mode; only mode 3 saves and restores a token. */
  s32 token;
  float blend;
  float t;
  p = (D_005ABA80 + ((*(*((s32 **) arg0))) * 0x8380)) + ((*((s8 *) (arg0 + 0x28))) * 0x20E0);
  if (((*((s32 *) p)) == 0) && ((*((s32 *) (p + 4))) == 0))
  {
    *((void **) arg1) = &D_004700E0;
    *((s32 *) (arg1 + 4)) = 0;
    return 5;
  }
  if ((*((void **) (p + 0x3c))) == 0)
  {
    return 0;
  }
  if (*((s8 *) (p + 0x20a1)))
  {
    FUN_0012fbb0();
  }
  push_vu_register_state(0);
  initialize_identity_matrix(0);
  if (*((s8 *) (p + 0x20a0)))
  {
    blend = 1.0f;
    if ((*((float *) (p + 0x2090))) != 0.0f)
    {
      blend = 1.0f / (*((float *) (p + 0x2090)));
      if (!(blend <= 1.0f))
      {
        blend = 1.0f;
      }
      t = (*((volatile float *) (p + 0x2090))) - D_004708F8;
      *((float *) (p + 0x2090)) = t;
      if (t < 0.0f)
      {
        *((float *) (p + 0x2090)) = 0.0f;
      }
    }
    apply_motion_object_blend(*((void **) (p + 0x3c)), 0.0f, blend);
    if (*((s8 *) (arg0 + 0x29)))
    {
      prepare_resource_transform_matrix(*((void **) (p + 0x3c)));
    }
  }
  if ((*((float *) (p + 0x2094))) != 0.0f)
  {
    q = *((u8 **) ((*((u8 **) (p + 0x3c))) + 0x408));
    vec[0] = *((float *) (q + 0x30));
    vec[1] = *((float *) (q + 0x34));
    vec[2] = *((float *) (q + 0x38));
    vec[3] = *((float *) (q + 0x3c));
    vec[4] = *((float *) (p + 0x2094));
    build_transform_scene_matrix_vectors(D_005BCE60, vec, 0);
    set_render_context_mode(1);
    write_render_scaled_basis(D_005BCE60, D_005BCEA0, D_005BCED0);
    i = 0;
    matrix = D_005BCE60;
    do
    {
      update_render_context_slot(i, 1, matrix, matrix + 0x40);
      i++;
      matrix += 0x10;
    }
    while (i < 4);
  }
  if ((*((s8 *) (p + 0x20a3))) == 1)
  {
    update_render_state_words(0x700, 0, 0, 0x200, 0);
    update_render_state_words(0x800, 0, 0, 0x800, 0);
    copy_global_render_float_quad((s128 *)(p + 0x20b0));
  }
  else
  {
    if ((*((s8 *) (p + 0x20a3))) == 2)
    {
      update_render_state_words(0x700, 0, 0, 0x300, 0);
      update_render_state_words(0x800, 0, 0, 0x800, 0);
      copy_global_render_float_quad((s128 *)(p + 0x20b0));
    }
    else
    {
      if ((*((s8 *) (p + 0x20a3))) == 3)
      {
        update_render_state_words(0x700, 0, 0, 0x300, 0);
        update_render_state_words(0x800, 0, 0, 0x800, 0);
        update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
        update_render_value_pair_a(0, 0x44);
        token = update_render_state_token_pair(0, 0x7000d);
        copy_global_render_float_quad((s128 *)(p + 0x20b0));
      }
    }
  }
  D_00470238 = *((s32 *) (p + 0x2098));
  if (*((u8 **) (p + 0x24)))
  {
    set_resource_translation_context(*((u8 **) (p + 0x24)), *((s32 *) (p + 0x209c)));
  }
  set_shared_render_control_value(0x42);
  saved_render_control = get_shared_render_control_value();
  update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
  update_render_value_pair_a(1, saved_render_control);
  process_resource_transform_object(*((void **) (p + 0x3c)));
  update_render_state_words(0, 0x20000000, 0, 0, 0);
  update_render_value_pair_a(1, 0x44);
  D_0046FD80 = 0.025f;
  copy_global_render_float_quad((s128 *)get_render_float_quad_source());
  update_render_state_words(0x13c00720, 0, 0, 0x10400200, 0);
  process_resource_transform_object(*((void **) (p + 0x3c)));
  set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
  update_render_state_words(0, 0x13c00720, 0, 0, 0);
  pop_vu_register_states(1);
  if (*((s8 *) (p + 0x20a3)))
  {
    update_render_state_words(0, 0x700, 0, 0, 0);
    update_render_state_words(0, 0x800, 0, 0, 0);
    if ((*((s8 *) (p + 0x20a3))) == 3)
    {
      update_render_state_words(0, 0x20000000, 0, 0, 0);
      update_render_state_token_pair(0, token);
    }
  }
  *((s8 *) (p + 0x20a0)) = 0;
  return 0;
}
