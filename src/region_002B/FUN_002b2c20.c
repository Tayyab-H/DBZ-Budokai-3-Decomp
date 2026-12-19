#include "m2c_prelude.h"

M2C_UNK FUN_002b1ff0();
M2C_UNK FUN_002b2400();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
s32 update_render_state_token_pair();
extern s32 D_00470900;

void FUN_002b2c20(void *arg0)
{
  s32 temp_a1;
  s32 temp_s1;
  void *temp_s0;
  s32 new_var;
  queue_zbuf_register_update(0, 1);
  new_var = (temp_s1 = update_render_state_token_pair(0, 0x30000));
  temp_a1 = *((s32 *) (((s8 *) arg0) + 0x30));
  temp_s0 = (void *) ((D_00470900 + (temp_a1 * 0x1C8)) + 0x48);
  push_render_state_record(0, temp_a1);
  load_default_render_state_record(0);
  FUN_002b2400(temp_s0);
  *((s32 *) (((s8 *) temp_s0) + 0xE0)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0xE0))) + 1);
  *((s32 *) (((s8 *) temp_s0) + 0x140)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0x140))) + 1);
  FUN_002b1ff0(temp_s0);
  *((s32 *) (((s8 *) temp_s0) + 0x110)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0x110))) + 1);
  *((s32 *) (((s8 *) temp_s0) + 0x170)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0x170))) + 1);
  *((s32 *) (((s8 *) temp_s0) + 0x1A0)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0x1A0))) + 1);
  pop_render_state_record();
  update_render_state_token_pair(0, temp_s1);
  queue_zbuf_register_update(0, 0);
}


