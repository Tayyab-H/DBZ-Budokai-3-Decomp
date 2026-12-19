#include "m2c_prelude.h"

void emit_tiled_quad_packet(s32 a, u8 *b, s32 c, s32 d, s32 e, f32 f);
M2C_UNK queue_zbuf_register_update();
M2C_UNK retire_tcb_record();
extern f32 D_004703BC;
extern s32 D_005AA5A4[];

void advance_hyper_control_overlay_fade_out(u8 *arg0)
{
  s8 *new_var;
  f32 temp_f0;
  f32 temp_f1;
  f32 temp_f4;
  u8 *temp_s0;
  temp_s0 = arg0 + 0x30;
  temp_f1 = (*((f32 *) (((s8 *) arg0) + 0x40))) - D_004703BC;
  new_var = (s8 *) temp_s0;
  *((f32 *) (((s8 *) arg0) + 0x40)) = temp_f1;
  if (temp_f1 < 0.0f)
  {
    *((f32 *) (new_var + 0x10)) = 0.0f;
    retire_tcb_record();
    *D_005AA5A4 = 0;
  }
  temp_f4 = *((f32 *) (new_var + 0x10));
  if (temp_f4 <= 0.0f)
  {
    *((f32 *) (new_var + 0xC)) = 0.0f;
  }
  else
  {
    temp_f1 = (0.75f * D_004703BC) / temp_f4;
    temp_f0 = (*((f32 *) (new_var + 0xC))) - temp_f1;
    *((f32 *) (new_var + 0xC)) = temp_f0;
    if (temp_f0 < 0.0f)
    {
      *((f32 *) (((s8 *) temp_s0) + 0xC)) = 0.0f;
    }
  }
  queue_zbuf_register_update(0, 1);
  emit_tiled_quad_packet(0x900, arg0 + 0x30, -1, 0x44, 0, 0.0f);
  queue_zbuf_register_update(0, 0);
}

