#include "m2c_prelude.h"

M2C_UNK FUN_002a9780();
M2C_UNK FUN_002a9810();
M2C_UNK FUN_002a98a0();
M2C_UNK FUN_002aa0f0();
M2C_UNK FUN_002aa1b0();
M2C_UNK FUN_002aa260();
M2C_UNK FUN_002aa340();
M2C_UNK launch_script_thread_from_callback_slot();
M2C_UNK thunk_FUN_002a9c00();
M2C_UNK thunk_FUN_002a9ea0();
extern void *D_0047097C;

void FUN_00305cb0(void)
{
  s8 *s0 = (s8 *) D_0047097C;
  s8 *p;
  p = *(s8 **)(s0 + 0x6C);
  thunk_FUN_002a9ea0(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x70);
  FUN_002aa340(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x74);
  thunk_FUN_002a9c00(*(s32 *)(s0 + 4), 0, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x54);
  thunk_FUN_002a9ea0(*(s32 *)(s0 + 4), 1, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x58);
  FUN_002aa340(*(s32 *)(s0 + 4), 1, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x5C);
  thunk_FUN_002a9c00(*(s32 *)(s0 + 4), 1, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x30);
  FUN_002aa1b0(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x3C);
  FUN_002aa0f0(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x40);
  FUN_002aa0f0(*(s32 *)(s0 + 4), 1, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xD0);
  FUN_002a98a0(*(s32 *)(s0 + 4), 0, p, *(s32 *)(p + 0x50), *(s32 *)(p + 0x44));
  p = *(s8 **)(s0 + 0xCC);
  FUN_002a9810(*(s32 *)(s0 + 4), 0xF, p, *(s32 *)(p + 0x50), *(s32 *)(p + 0x44));
  p = *(s8 **)(s0 + 0xC8);
  FUN_002a9780(*(s32 *)(s0 + 4), 0xF, p, *(s32 *)(p + 0x50), *(s32 *)(p + 0x44));
  p = *(s8 **)(s0 + 0x88);
  thunk_FUN_002a9ea0(*(s32 *)(s0 + 4), 2, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x8C);
  FUN_002aa340(*(s32 *)(s0 + 4), 2, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x90);
  thunk_FUN_002a9c00(*(s32 *)(s0 + 4), 2, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x94);
  FUN_002aa260(*(s32 *)(s0 + 4), 2, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x98);
  thunk_FUN_002a9ea0(*(s32 *)(s0 + 4), 3, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0x9C);
  FUN_002aa340(*(s32 *)(s0 + 4), 3, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xA0);
  thunk_FUN_002a9c00(*(s32 *)(s0 + 4), 3, 0, p, *(s32 *)(p + 0x50));
  p = *(s8 **)(s0 + 0xA4);
  FUN_002aa260(*(s32 *)(s0 + 4), 3, 0, p, *(s32 *)(p + 0x50));
  launch_script_thread_from_callback_slot(*(s32 *)(s0 + 4), 0);
}
