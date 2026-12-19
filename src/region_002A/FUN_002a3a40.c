#include "m2c_prelude.h"

M2C_UNK FUN_00298b70();
M2C_UNK FUN_002a80d0();
s32 FUN_002a8330();
s32 queue_file_read_by_id();
s32 register_tcb();
extern M2C_UNK D_002A3A10[];
extern s32 D_004700AC;
extern u8 *D_004708D0;
extern void FUN_002a6e40();
extern M2C_UNK D_0046EA68[];

s32 FUN_002a3a40(u8 *arg0)
{
  s32 temp_s0;
  s32 temp_s2;
  s8 *new_var;
  s32 temp_s4;
  s32 temp_s3;
  u8 *temp_s3_2;
  temp_s2 = D_004700AC;
  temp_s0 = *(*((s32 **) (((s8 *) arg0) + 0)));
  temp_s2 = D_004700AC;
  if (((temp_s0 && temp_s0) && temp_s0) != 0)
  {
  }
  temp_s4 = (temp_s2 >> 0x10) & 0xFFFF;
  temp_s3 = FUN_002a8330(temp_s4);
  if (temp_s4 != 0xBB8)
  {
    FUN_00298b70(temp_s2, temp_s2 | 0x8000);
  }
  FUN_002a80d0();
  temp_s3_2 = D_004708D0;
  *((s32 *) (((s8 *) temp_s3_2) + 0x18)) = queue_file_read_by_id(temp_s3, 0, 1);
  *((s32 *) (((s8 *) temp_s3_2) + 0x14)) = temp_s2;
  *((s32 *) (((s8 *) temp_s3_2) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_s3_2) + 8)) = register_tcb(&FUN_002a6e40, 0, 0x2000, 0x4000, 0, &D_0046EA68);
  new_var = (s8 *) D_004708D0;
  D_004700AC = -1;
  *((s32 *) (new_var + 0)) = temp_s0;
  *((s32 *) (new_var + 0x10)) = 1;
  *((s32 *) (new_var + 0x3C)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &(*D_002A3A10);
  return (!((*((s32 *) (((s8 *) D_004708D0) + 0xC))) & 2)) ? (3) : (1);
}




