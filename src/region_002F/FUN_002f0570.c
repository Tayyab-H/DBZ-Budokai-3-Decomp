#include "m2c_prelude.h"

void FUN_002b6140(void);
void FUN_002f27b0(void);
u8 *allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(void *, s32, s32);
u8 *register_tcb(void *, s32, s32, s32, s32, void *);
extern s32 D_0046F728[];
extern s32 D_0046F718[];
extern u8 *D_00470968;
extern void FUN_002f0160();

u8 *FUN_002f0570(s16 arg0)
{
  s16 *p;
  u8 *t;
  u8 *g;
  g = D_00470968;
  *(u8 **)(g + 0xC) = t = register_tcb(FUN_002f0160, 0, 0x2800, 8, 2, D_0046F718);
  *(s16 **)(t + 0x30) = p = (s16 *)allocate_pool_block(0x248, 0, D_0046F728, 0xB0);
  memset_001258f8(p, 0, 0x248);
  p[0] = 1;
  p[1] = -1;
  p[5] = arg0 + 0x1E;
  p[6] = 0;
  p[7] = 0;
  FUN_002b6140();
  FUN_002f27b0();
  return t;
}
