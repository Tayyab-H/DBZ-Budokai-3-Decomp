#include "m2c_prelude.h"

void register_tcb(void *fn, int a1, int a2, int a3, int t0, void *t1);
extern void FUN_0025ba50();
extern void FUN_0025ba60();
extern void FUN_0025ba90();
extern char D_0046AF78[];
extern char D_0046AF88[];
extern char D_0046AF98[];

void FUN_0025be50(void)
{
  register_tcb(&FUN_0025ba90, 0, 0x3800, 0x400, 0x800002, D_0046AF78);
  register_tcb(&FUN_0025ba60, 0, 0x3900, 0x400, 0x800002, D_0046AF88);
  register_tcb(&FUN_0025ba50, 0, 0x39F0, 0x400, 0x800002, D_0046AF98);
}
