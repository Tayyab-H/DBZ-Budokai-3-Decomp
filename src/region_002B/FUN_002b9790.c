#include "m2c_prelude.h"

s32 FUN_002c0630(s32, s32, s32);
void *allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(void *, s32, s32);
void *register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_004705F8(void);
extern char D_0046ED70[];
extern char D_0046ED80[];
extern void *D_0047090C;
extern void FUN_002b93d0();

void FUN_002b9790(s8 arg0, s8 arg1)
{
  u8 *g = D_0047090C;
  u8 *p;
  g = *(void **)(g + 0x10) = register_tcb(FUN_002b93d0, 0, 0x1001, 8, 2, D_0046ED70);
  p = *(void **)(g + 0x30) = allocate_pool_block(0x6C, 0, D_0046ED80, 0xDA);
  memset_001258f8(p, 0, 0x6C);
  *(s32 *)(p + 0x54) = FUN_002c0630(0x10805, 0x2000, 0);
  p[0x64] = arg0;
  p[0x5E] = arg1;
  p[0x5F] = 2;
  set_global_flag_004705F8();
}
