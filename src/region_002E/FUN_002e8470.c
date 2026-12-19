#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
s32 register_tcb(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern u8 D_0046F570[];
M2C_UNK set_global_flag_004705F8();
M2C_UNK update_gs_display_mode();
extern void *D_0047094C;
extern void FUN_002e8340();

void FUN_002e8470(void)
{
  s32 temp_v0;
  int new_var;
  void *temp_s0;
  temp_s0 = D_0047094C;
  temp_v0 = register_tcb(&FUN_002e8340, 0, 0x1001, 8, 2, D_0046F570);
  *((s32 *) (((s8 *) temp_s0) + 4)) = temp_v0;
  memset_001258f8(temp_v0 + 0x30, 0, 0x14);
  update_gs_display_mode(0);
  set_global_flag_004705F8();
}



