#include "m2c_prelude.h"

void * register_tcb(void *fn, u32 arg1, u32 arg2, u32 arg3, u32 arg4, void *arg5);
M2C_UNK set_global_flag_004705F8();
extern void FUN_0030eff0();
extern u8 D_0046FC10[];

void FUN_0030f220(void)
{
  *((s16 *) (((s8 *) register_tcb(&FUN_0030eff0, 0, 0x3000, 8, 2, D_0046FC10)) + 0x34)) = 0;
  set_global_flag_004705F8();
}


