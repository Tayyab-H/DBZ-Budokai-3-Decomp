#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
u8 * register_tcb();
extern M2C_UNK D_0046FC20[];
extern M2C_UNK D_0046FC30[];
extern void FUN_00310080();

u8 *FUN_00310300(s32 arg0, s16 arg1)
{
  int new_var;
  u8 *temp_v0;
  u8 *temp_s0;
  temp_s0 = register_tcb(&FUN_00310080, 0, 0x2B00, 8, 2, &D_0046FC20);
  temp_v0 = (*((u8 **) (((s8 *) temp_s0) + 0x30)) = allocate_pool_block(0x14, 0, &(*D_0046FC30), 0x8A));
  memset_001258f8(temp_v0, 0, 0x14);
  *((s32 *) (((s8 *) temp_v0) + 8)) = arg0;
  *((s16 *) (((s8 *) temp_v0) + 0xC)) = arg1;
  *((s8 *) (((s8 *) temp_v0) + 0xE)) = 1;
  *((s8 *) (((s8 *) temp_v0) + 0xF)) = 1;
  return temp_s0;
}




