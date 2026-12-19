#include "m2c_prelude.h"

M2C_UNK FUN_0012f2c0();
void emit_tiled_quad_packet(s32, void *, s32, s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
s32 update_render_state_token_pair();
typedef struct {
    u32 w[4];
} Quad16;
extern Quad16 D_0044F710;
extern void *D_0046FDFC;
extern s32 D_00470688;

void FUN_0021b870(void)
{
  Quad16 sp20;
  void *temp_s0;
  void *new_var;
  temp_s0 = D_0046FDFC;
  FUN_0012f2c0();
  queue_zbuf_register_update(2, 1);
  D_00470688 = update_render_state_token_pair(2, 0x30000);
  sp20 = D_0044F710;
  emit_tiled_quad_packet(0x902, &sp20, -1, 0x48, 0, 0.0f);
  update_render_state_token_pair(2, 0x33001);
  if (*(s32 *)((s8 *)temp_s0 + 0xDF8) != 0) {
    new_var = D_0046FDFC;
    if (!(*(f32 *)((s8 *)new_var + 0xE00) < *(f32 *)((s8 *)new_var + 0xE04))) {
      emit_tiled_quad_packet(0x902, (u8 *)new_var + 0xE20, -1, 0x44, 0, 0.0f);
    }
  }
  push_render_state_record(0);
  load_default_render_state_record(0);
}
