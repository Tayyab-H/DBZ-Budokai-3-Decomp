#include "m2c_prelude.h"

void FUN_002b6140(void);
u8 *allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(void *, s32, s32);
u8 *register_tcb(void *, s32, s32, s32, s32, void *);
extern s8 D_0046FB78[];
extern s8 D_0046FB90[];
extern s16 D_005C412E[];
extern s16 D_005C4132[];
extern void FUN_0030cf60();

u8 *FUN_0030d480(u8 arg0, u8 arg1, u8 arg2)
{
  u8 *p;
  u8 *temp_s0;
  temp_s0 = register_tcb(&FUN_0030cf60, 0, 0x2800, 8, 2, D_0046FB78);
  *(u8 **)(temp_s0 + 0x30) = (p = allocate_pool_block(0x6B8, 0, D_0046FB90, 0x9B));
  memset_001258f8(p, 0, 0x6B8);
  *(s16 *)(p + 0) = 1;
  *(s16 *)(p + 2) = -1;
  *(u8 *)(p + 0xA) = arg0;
  *(u8 *)(p + 0xB) = arg1;
  *(u8 *)(p + 0xC) = arg2;
  *(s8 *)(p + 0xD) = 0;
  *(s8 *)(p + 0xE) = -1;
  *(s16 *)(p + 0x10) = 0;
  *(s32 *)(p + 0x18) = 0x3F800000;
  *(s16 *)(p + 0x14) = D_005C412E[*(s8 *)(p + 0xB)];
  *(s16 *)(p + 0x12) = D_005C4132[*(s8 *)(p + 0xB)];
  FUN_002b6140();
  return temp_s0;
}
