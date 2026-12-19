#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK initialize_view_transform_parameters();
u8 * register_tcb(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern M2C_UNK D_0046ED20[];
extern M2C_UNK D_0046ED30[];
extern void FUN_002b7140();
extern void FUN_002b7180();

u8 *FUN_002b7270(s16 arg0, s16 arg1, s16 arg2)
{
  u8 *temp_s0;
  u8 *temp_v0;
  temp_s0 = register_tcb(&FUN_002b7140, &FUN_002b7180, 0x2A00, 8, 2, &D_0046ED20);
  temp_v0 = allocate_pool_block(0xF0, 0, &(*D_0046ED30), 0x4D);
  *((u8 **) (((s8 *) temp_s0) + 0x30)) = temp_v0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
  *((s16 *) (((s8 *) temp_v0) + 0xB0)) = 0;
  *((s16 *) (((s8 *) temp_v0) + 0xB2)) = arg0;
  *((s16 *) (((s8 *) temp_v0) + 0xB4)) = arg1;
  *((s16 *) (((s8 *) temp_v0) + 0xB6)) = arg2;
  *((s16 *) (((s8 *) temp_v0) + 0xB8)) = -1;
  *((s16 *) (((s8 *) temp_v0) + 0xBA)) = -1;
  *((s32 *) (((s8 *) temp_v0) + 0xE0)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_v0) + 0xE4)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_v0) + 0xE8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xBC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC0)) = 0;
  initialize_view_transform_parameters(((u8 *) temp_v0) + 0x10, -1);
  return temp_s0;
}

