#include "m2c_prelude.h"

s32 allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(s32, s32, s32);
void *register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_004705F8(void);
extern char D_0046FA50[];
extern char D_0046FA70[];
extern void *D_00470988;
extern void FUN_00308500();

void FUN_00308980(void)
{
  void *p;
  s32 *q;
  s32 v;
  p = D_00470988;
  {
    u8 *t = register_tcb(&FUN_00308500, 0, 0x2000, 8, 2, D_0046FA50);
    *(void **)((u8 *)p + 0xC) = t;
    q = (s32 *)(t + 0x30);
    q[1] = 0xA;
  }
  v = allocate_pool_block(0x8c, 0, D_0046FA70, 0x99);
  *q = v;
  memset_001258f8(v, 0, 0x8c);
  set_global_flag_004705F8();
}
