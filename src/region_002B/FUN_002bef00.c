#include "m2c_prelude.h"
M2C_UNK FUN_00209e50();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_state_token_pair();
extern s32 D_0046FD18;
extern u8 *D_0047011C;
extern s32 D_00470238;

void FUN_002bef00(s32 arg0)
{
  s32 saved;
  s32 context;
  s32 p;
  saved = D_0046FD18;
  p = arg0 + 0x30;
  queue_zbuf_register_update(2, 1);
  push_vu_register_state((*((s32 *) p)) + 0x1A0);
  D_00470238 = 0;
  context = *((s32 *) (((s8 *) D_0047011C) + 0xD0));
  if (context != 0)
  {
    set_resource_translation_context(context, *((s32 *) (((s8 *) D_0047011C) + 0xD8)));
  }
  p = 0;
  goto test;
  loop:
  {
    push_vu_register_state(0);
    if ((*((s32 *) (((s8 *) ((((unsigned int) p) << 2) + ((s32) D_0047011C))) + 0x160))) != 0)
    {
      {
        u8 *vu_ptr0 = (u8 *) ((((s32) D_0047011C) + (p << 4)) + 0xE0);
        /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
      }
      FUN_00209e50(0);
      dispatch_descriptor_record_phase_callbacks(((s32 *) (D_0047011C + 0x160))[p]);
    }
    pop_vu_register_states(1);
    p = (s32) (((u32) p) + 1);
  }

  test:
  if (p < 8)
  {
    goto loop;
  }

  pop_vu_register_states(1);
  queue_zbuf_register_update(2, 0);
  update_render_state_token_pair(0, saved);
}

