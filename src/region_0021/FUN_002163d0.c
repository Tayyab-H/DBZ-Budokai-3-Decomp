#include "m2c_prelude.h"

u8 *FUN_00215320(s32, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
void memset_001258f8(void *, s32, s32);
extern s32 *D_0046FDD0;
extern void FUN_00212650();
extern void FUN_00215eb0();

void FUN_002163d0(u8 *arg0)
{
  u8 *v;
  u8 *new_var;
  s32 idx;
  u8 *s0;
  s32 a;
  v = FUN_00215320(0, 0x400);
  new_var = v + 0x18;
  idx = *((s16 *) (arg0 + 0x20));
  if (v != 0)
  {
    *((void **) (v + 8)) = FUN_00215eb0;
    *((void **) (v + 0xC)) = FUN_00212650;
    *((float *) (v + 0x18)) = 700.0f;
    s0 = v + 0x20;
    memset_001258f8(s0, 0, 0x50);
    a = D_0046FDD0[idx];
    if (a != 0)
    {
      *((s32 *) (v + 0x10)) = create_ordered_resource_record_with_children(a, 0x04000040, 0);
    }
    if ((*((s32 *) (v + 0x10))) != 0)
    {
      *((s32 *) (s0 + 0x20)) = D_0046FDD0[*((s16 *) (arg0 + 0x22))];
      *((s32 *) (s0 + 0x28)) = ((*((s16 *) (arg0 + 0x22))) << 5) + 0x03001000;
    }
  }
}

