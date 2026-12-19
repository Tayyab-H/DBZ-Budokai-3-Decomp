#include "m2c_prelude.h"

s32 FUN_002c0630();
M2C_UNK FUN_002e1bb0();
u8 * allocate_pool_block();
u8 * register_tcb(void *fn, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
M2C_UNK set_global_flag_004705F8();
extern M2C_UNK D_0046B410[];
extern M2C_UNK D_0046B400[];
extern u8 *D_004707D8;
extern void FUN_002679f0();

void FUN_00267c40(u8 arg0, u8 arg1)
{
  s8 *new_var;
  unsigned int temp_a3;
  u8 *temp_s0;
  s8 *new_var3;
  u8 *temp_v0;
  u8 *temp_v0_2;
  s8 *new_var2;
  temp_s0 = D_004707D8;
  temp_v0 = register_tcb(&FUN_002679f0, 0, 0x1001, 8, 2, D_0046B400);
  new_var3 = (s8 *) temp_v0;
  *((u8 **) (((s8 *) temp_s0) + 0x10)) = temp_v0;
  new_var2 = new_var3 + 0x30;
  *((s32 *) (new_var2 + 4)) = 0xA;
  temp_v0_2 = allocate_pool_block(0xAC, 0, &(*D_0046B410), 0xDE);
  *((u8 **) new_var2) = temp_v0_2;
  *((s32 *) (((s8 *) temp_v0_2) + 0)) = 0;
  *((s32 *) (((s8 *) temp_v0_2) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0_2) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0_2) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0_2) + 0x8C)) = 0;
  *((s16 *) (((s8 *) temp_v0_2) + 0x94)) = 1;
  *((u8 *) (((s8 *) temp_v0_2) + 0x98)) = arg1;
  *((u8 *) (((s8 *) temp_v0_2) + 0x96)) = arg0;
  new_var = (s8 *) temp_v0_2;
  *((u8 *) (new_var + 0x97)) = (u8) (((*((u8 *) (new_var + 0x98))) != 0) ? (7U) : (6U));
  if (((s32) (*((u8 *) (new_var + 0x96)))) >= ((s32) (*((u8 *) (new_var + 0x97)))))
  {
    *((u8 *) (new_var + 0x96)) = 0U;
  }
  temp_a3 = ((*((u8 *) (new_var + 0x98))) != 0) ? (0x32) : (0x52);
  *((s8 *) (new_var + 0x99)) = temp_a3;
  *((s32 *) (new_var + 0x9C)) = 0;
  *((s32 *) (new_var + 0x90)) = FUN_002c0630(0x107FF, 0x2000, 0, temp_a3);
  set_global_flag_004705F8();
  FUN_002e1bb0();
}
