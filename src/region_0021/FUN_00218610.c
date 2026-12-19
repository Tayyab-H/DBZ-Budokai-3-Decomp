#include "m2c_prelude.h"

void register_tcb(void *fn, int a1, int a2, int a3, int t0, void *t1);
extern void FUN_00216d20();
extern void FUN_00216ef0();
extern char D_00469CF8[];
extern char D_00469D00[];

void FUN_00218610(void)
{
  register_tcb(&FUN_00216ef0, 0, 0x5A00, 0x400, 0x40002, D_00469CF8);
  register_tcb(&FUN_00216d20, 0, 0x3780, 0x400, 0x40002, D_00469D00);
}
