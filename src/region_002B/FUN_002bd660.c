#include "m2c_prelude.h"

s32 register_tcb();
extern void *D_00470910;
extern void FUN_002bd3a0();
extern char D_0046EE10[];

void FUN_002bd660(s32 arg0, s32 arg1)
{
  s32 new_var;
  *((s32 *) (((s8 *) D_00470910) + 0x274)) = arg0;
  new_var = arg1;
  *((s32 *) (((s8 *) D_00470910) + 0x278)) = new_var;
  *((s32 *) (((s8 *) D_00470910) + 0x38)) = register_tcb(&FUN_002bd3a0, 0, arg0, 2, arg1, D_0046EE10);
}

