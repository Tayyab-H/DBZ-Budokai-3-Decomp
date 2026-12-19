#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
u8 * register_tcb();
extern M2C_UNK D_0046F788[];
extern M2C_UNK D_0046F778[];
extern void FUN_002f4880();

u8 *FUN_002f4b20(s16 arg0)
{
  u8 *temp_v0;
  u8 *temp_s0;
  temp_s0 = register_tcb(&FUN_002f4880, 0, 0x6000, 8, 2, &D_0046F778);
  temp_v0 = (*((u8 **) (((s8 *) temp_s0) + 0x30)) = allocate_pool_block(0x18, 0, &(*D_0046F788), 0x47));
  memset_001258f8(temp_v0, 0, 0x18);
  *((s16 *) (((s8 *) temp_v0) + 0xC)) = arg0;
  return temp_s0;
}
