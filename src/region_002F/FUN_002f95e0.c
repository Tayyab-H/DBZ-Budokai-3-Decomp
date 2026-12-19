#include "m2c_prelude.h"

M2C_UNK FUN_002f91b0();
M2C_UNK FUN_002f91c0();
M2C_UNK FUN_002f92f0();
u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
u8 *register_tcb();
extern M2C_UNK D_0046F7E0[];
extern M2C_UNK D_0046F7F0[];

u8 *FUN_002f95e0(s8 arg0, s8 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5, s16 arg6, s32 arg7, s32 arg8)
{
  u8 *temp_s1;
  u8 *temp_v0;
  temp_s1 = register_tcb(&FUN_002f91b0, 0, arg5, 8, 2, &D_0046F7E0);
  temp_v0 = (*((u8 **)(temp_s1 + 0x30)) = allocate_pool_block(0x5B8, 0, &D_0046F7F0, 0x65));
  memset_001258f8(temp_v0, 0, 0x5B8);
  *((s32 *)(temp_v0 + 0)) = arg7;
  *((s32 *)(temp_v0 + 4)) = arg8;
  *((s8 *)(temp_v0 + 9)) = arg1;
  *((s8 *)(temp_v0 + 0xA)) = 1;
  *((s8 *)(temp_v0 + 0xB)) = arg0;
  *((s16 *)(temp_v0 + 0xE)) = arg6;
  *((s32 *)(temp_v0 + 0x24)) = 0x3F800000;
  *((s32 *)(temp_v0 + 0x28)) = 0x3F800000;
  *((s32 *)(temp_v0 + 0x2C)) = 0;
  *((s32 *)(temp_v0 + 0x30)) = arg4;
  FUN_002f91c0(temp_s1, arg2);
  FUN_002f92f0(temp_s1, 6, arg3);
  return temp_s1;
}
