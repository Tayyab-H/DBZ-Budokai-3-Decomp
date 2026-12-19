#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern u8 *D_00470570;
extern f32 D_004E0614[];

void FUN_001e9e30(void)
{
  s32 var_s1;
  s32 var_s0;
  u8 *temp_s3;
  u8 *new_var;
  u8 *var_s2;
  var_s1 = 0;
  var_s0 = 0;
  new_var = D_00470570 + 0x290;
  *((s32 *) (((s8 *) D_00470570) + 0x5C0)) = 0x12000000;
  var_s2 = new_var;
  do
  {
    *((f32 *) (((s8 *) var_s2) + 0x3C)) = (f32) (*D_004E0614);
    *((s32 *) (((s8 *) var_s2) + 0x40)) = 0;
    temp_s3 = (D_00470570 + var_s0) + 0x290;
    memset_001258f8(temp_s3 + 0x44, 0, 0x80);
    *((s32 *) (((s8 *) temp_s3) + 0xC4)) = 0;
    var_s2 += 0xCC;
    *((s32 *) (((s8 *) temp_s3) + 0xC8)) = 0;
    var_s1 += 1;
    var_s0 += 0xCC;
  }
  while (var_s1 < 4);
}



