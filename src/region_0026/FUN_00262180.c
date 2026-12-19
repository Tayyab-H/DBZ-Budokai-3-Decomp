#include "m2c_prelude.h"

typedef struct { f32 v[4]; } V4;
void emit_tiled_quad_packet(s32, V4 *, s32, s32, s32, f32);
s32 update_render_state_token_pair(s32, s32);
extern V4 D_00452E00;

void FUN_00262180(f32 fparg0)
{
  V4 sp20;
  s32 temp_s0;
  sp20 = D_00452E00;
  sp20.v[3] = fparg0;
  temp_s0 = update_render_state_token_pair(0, 0x30000);
  emit_tiled_quad_packet(0x900, &sp20, -1, 0x44, 0, 0.0f);
  update_render_state_token_pair(0, temp_s0);
}
