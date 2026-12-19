#include "m2c_prelude.h"

void emit_tiled_quad_packet(s32, void *, s32, s32, s32, f32);
M2C_UNK queue_zbuf_register_update();
extern f32 D_004703BC;
extern void render_hyper_control_overlay();

void advance_hyper_control_overlay_fade_in(u8 *arg0)
{
  M2C_UNK *var_v0;
  f32 temp_f0;
  f32 temp_f1;
  f32 temp_f3;
  int new_var;
  u8 *temp_v1;
  temp_v1 = arg0 + 0x30;
  temp_f1 = (*((f32 *) (((s8 *) arg0) + 0x40))) - D_004703BC;
  new_var = 0;
  if ((*(f32 *)(arg0 + 0x40) = temp_f1) < 0.0f)
  {
    var_v0 = (M2C_UNK *)render_hyper_control_overlay;
    *(f32 *)(temp_v1 + 0x10) = 0.0f;
    *(M2C_UNK **)(arg0 + 0x1C) = var_v0 == 0 ? 0 : var_v0;
  }
  temp_f3 = *((f32 *) (((s8 *) temp_v1) + 0x10));
  if (temp_f3 <= new_var)
  {
    *((f32 *) (temp_v1 + 0xC)) = 0.75f;
  }
  else
  {
    temp_f1 = 0.75f;
    *((f32 *) (temp_v1 + 0xC)) += (temp_f1 * D_004703BC) / temp_f3;
    temp_f0 = *((f32 *) (temp_v1 + 0xC));
    if (!(temp_f0 <= temp_f1))
    {
      *((f32 *) (temp_v1 + 0xC)) = temp_f1;
    }
  }
  queue_zbuf_register_update(0, 1);
  emit_tiled_quad_packet(0x900, arg0 + 0x30, -1, 0x44, 0, 0.0f);
  queue_zbuf_register_update(0, 0);
}

