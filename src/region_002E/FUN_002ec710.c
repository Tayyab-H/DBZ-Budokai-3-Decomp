#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
u8 * register_tcb();
M2C_UNK set_global_flag_004705F8();
extern M2C_UNK D_0046F6A8[];
extern M2C_UNK D_0046F698[];
extern u8 *D_0047095C;
extern void FUN_002ec3b0();

void FUN_002ec710(s32 arg0)
{
  u8 *temp_s0;
  u8 *temp_v0;
  s32 *temp_s1;
  u8 *temp_v0_2;

  temp_s0 = D_0047095C;
  temp_v0 = register_tcb(&FUN_002ec3b0, 0, 0x2000, 8, 2, D_0046F698);
  *((u8 **) (temp_s0 + 8)) = temp_v0;
  temp_s1 = (s32 *) (temp_v0 + 0x30);
  *((u8 **) temp_s1) = temp_v0_2 = allocate_pool_block(0x68, 0, D_0046F6A8, 0x97);
  temp_s1[1] = 0xA;
  memset_001258f8(temp_v0_2, 0, 0x68);
  *((s8 *) (temp_v0_2 + 0x51)) = (s8) (arg0 == 0);
  *((s8 *) (temp_v0_2 + 0x52)) = (s8) (arg0 == 2);
  set_global_flag_004705F8();
}
