#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_004705F8(void);
extern void FUN_002de250();
extern u8 *D_00470934;
extern s32 D_0046F398[];
extern void FUN_002dfec0();

void FUN_002e1870(void)
{
  u8 *temp_s0;
  temp_s0 = D_00470934;
  *((s32 *) (((s8 *) temp_s0) + 0x320)) = register_tcb(&FUN_002dfec0, 0, 0x5000, 0x4000, 2, D_0046F398);
  *((s32 *) (((s8 *) temp_s0) + 0x414)) = 0;
  *((void **) (((s8 *) temp_s0) + 0x344)) = (void *)FUN_002de250;
  set_global_flag_004705F8();
}
