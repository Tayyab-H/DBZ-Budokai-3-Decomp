#include "m2c_prelude.h"

void emit_tiled_quad_packet(int, s8 *, int, int, f32, int);
M2C_UNK queue_zbuf_register_update();
s32 update_render_state_token_pair();

void FUN_002621f0(f32 fparg0)
{
  s8 sp20[16];
  unsigned int new_var;
  s8 *new_var2;
  f32 sp2C;
  s32 temp_s0;
  int var_v0;
  var_v0 = 0x10;
  new_var2 = sp20;
  new_var2 = new_var2;
  new_var = 0;
  if (new_var2 != ((void *) new_var))
  {
    do
    {
      *new_var2 = new_var;
      var_v0 -= 1;
      new_var2 += 1;
    }
    while (var_v0 != new_var);
  }
  *(f32 *)(sp20 + 12) = fparg0;
  temp_s0 = update_render_state_token_pair(0, 0x30000);
  queue_zbuf_register_update(0, 1);
  emit_tiled_quad_packet(0x900, sp20, -1, 0x44, 0.0f, 0);
  update_render_state_token_pair(new_var, temp_s0);
  queue_zbuf_register_update(new_var, new_var);
}



