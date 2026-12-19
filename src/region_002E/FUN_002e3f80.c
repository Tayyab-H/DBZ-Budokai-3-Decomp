#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
u8 * register_tcb(void *a0, s32 a1, unsigned long a2, s32 a3, s32 t0, void *t1);
extern M2C_UNK D_002E3E30[];
extern M2C_UNK D_0046F4A0[];
extern u8 *D_00470944;

void FUN_002e3f80(unsigned long arg0, s32 unused_mode)
{
  s32 *new_var;
  u8 *temp_s0;
  D_00470944 = register_tcb(&(*D_002E3E30), 0, arg0, 0x200, 2, &(*D_0046F4A0));
  temp_s0 = ((u8 *) D_00470944) + 0x30;
  new_var = (s32 *) (((s8 *) D_00470944) + 0x30);
  memset_001258f8(temp_s0, 0, 0x30);
  *new_var = queue_file_read_by_id(0x1081F, 0, 0);
  *((s32 *) (((s8 *) temp_s0) + 4)) = queue_file_read_by_id(0x1081D, 0, 0);
  *((s32 *) (((s8 *) temp_s0) + 8)) = queue_file_read_by_id(0x1081E, 0, 0);
  *((s32 *) (((s8 *) temp_s0) + 0x18)) = 1;
}
