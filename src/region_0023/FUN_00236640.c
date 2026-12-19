#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern u8 D_0058BBB0[0x1000];

s32 FUN_00236640(void *arg0)
{
  u8 *var_s1;
  u8 *var_s3;
  u8 *var_s2;
  u8 *new_var;
  s32 var_s0;
  s32 var_v0;
  var_v0 = 0;
  new_var = (u8 *) arg0;
  var_s0 = 0;
  var_s1 = new_var;
  if (0 < (*((s16 *) (var_s1 + 0x150))))
  {
    var_s2 = new_var;
    new_var = var_s1 + 0x150;
    var_s3 = D_0058BBB0;
    do
    {
      var_v0 = queue_file_read_by_id(0x1B9, 0, 1);
      *((s32 *) var_s3) = var_v0;
      var_s0 += 1;
      *((s8 *) (var_s3 + 0x14)) = *((s16 *) (var_s2 + 0x20));
      var_s2 += 0x50;
      var_s3 += 0xC0;
    }
    while (var_s0 < (*((s16 *) new_var)));
  }
  return var_v0;
}


