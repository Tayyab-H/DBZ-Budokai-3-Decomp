#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(s32);
extern void *D_004708B4;
extern void FUN_0029a250();
extern u8 D_0046BBB8[];

void FUN_0029ae60(s32 arg0, s32 arg1, s8 arg2)
{
  s32 temp_a0;
  *((s32 *) (((s8 *) D_004708B4) + 0x1A0)) = arg0;
  *((s32 *) (((s8 *) D_004708B4) + 0x1A4)) = arg1;
  *((s8 *) (((s8 *) D_004708B4) + 0x19E)) = arg2;
  *((s8 *) (((s8 *) D_004708B4) + 0x19D)) = 0;
  temp_a0 = *((s32 *) (((s8 *) D_004708B4) + 0x28));
  if (temp_a0 != 0)
  {
    retire_tcb_record(temp_a0);
  }
  *((s32 *) (((s8 *) D_004708B4) + 0x28)) = register_tcb(FUN_0029a250, 0, arg0, 2, arg1, D_0046BBB8);
}
