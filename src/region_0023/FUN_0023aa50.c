#include "m2c_prelude.h"

void FUN_0023a000(void *, s32);
s32 find_character_animation_scale_key_index();
void memset_001258f8(void *, s32, s32);
u8 *register_tcb(void *, void *, s32, s32, s32, char *);
void sprintf_00127488(char *, void *, s32);
extern char D_0046AC18[];
extern char D_0046AC28[];
extern u8 *D_0058BF30[];
extern void FUN_00239e80();
extern void FUN_00239f60();
extern void FUN_0023a3b0();

void FUN_0023aa50(s32 arg0, s32 arg1)
{
  char buf[16];
  s32 idx;
  u8 **slot;
  u8 *p;
  u8 *q;
  idx = find_character_animation_scale_key_index();
  slot = &D_0058BF30[idx];
  if (*slot == 0)
  {
    sprintf_00127488(buf, D_0046AC18, idx);
    *slot = register_tcb(FUN_0023a3b0, FUN_00239f60, 0x5410, 0x1000, 0x2000000, buf);
    p = *slot + 0x30;
    memset_001258f8(p, 0, 0x28);
    *(s32 *)(p + 4) = idx;
    *(s32 *)(p + 8) = arg1;
    FUN_0023a000(p, 0);
    sprintf_00127488(buf, D_0046AC28, idx);
    *(u8 **)(p + 0x20) = register_tcb(FUN_00239e80, 0, 0x3A10, 0x1000, 0x2000000, buf);
    q = *(u8 **)(p + 0x20) + 0x30;
    memset_001258f8(q, 0, 4);
    *(u8 **)q = p;
  }
}
