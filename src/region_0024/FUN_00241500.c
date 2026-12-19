#include "m2c_prelude.h"

M2C_UNK FUN_00209b50();
u8 * FUN_00215320(s16, s32);
s32 create_ordered_resource_record_with_children();
void *memset_001258f8(void *, s32, u32);
extern s32 D_0046FE44;
extern s32 D_0058CA08[];
extern void FUN_00212480();
extern void FUN_00212650();

void FUN_00241500(int arg0, s32 arg1)
{
  u8 *temp_s2;
  u8 *temp_v0;
  u8 *temp_s0;
  s32 temp_a0;
  temp_s2 = (u8 *) (D_0046FE44 + (arg0 << 7));
  temp_v0 = FUN_00215320(arg0, 4);
  if (temp_v0 != 0)
  {
    struct { s32 pad[2]; void (*f1)(); void (*f2)(); } *obj = (void *) temp_v0;
    obj->f1 = FUN_00212480;
    obj->f2 = FUN_00212650;
    temp_s0 = temp_v0 + 0x20;
    memset_001258f8(temp_v0 + 0x20, 0, 0x50);
    *(s32 *) (temp_v0 + 0x10) = create_ordered_resource_record_with_children(D_0058CA08[arg1], (arg0 != 0) ? 0x400020 : 0x400010, 0);
    temp_a0 = *(s32 *) (temp_v0 + 0x10);
    if (temp_a0 != 0)
    {
      FUN_00209b50(temp_a0, *(s32 *) (temp_s2 + 0x20), 0);
      *(s32 *) (temp_s0 + 0x20) = D_0058CA08[0];
      *(s32 *) (temp_s0 + 0x28) = 0x03002000;
    }
  }
}



