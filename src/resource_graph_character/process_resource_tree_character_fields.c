#include "m2c_prelude.h"

s32 evaluate_character_resource_selector(u8 *, s32);
void func_22E8C0(u8 *, s32);
extern u8 D_004E0660[];
extern u8 D_0058BBB0[];

void process_resource_tree_character_fields(u8 *arg0, u8 *arg1)
{
  s32 temp_s3;
  s32 var_s3;
  u8 *temp_a1;
  u8 *temp_s0;
  u8 *var_s0;
  u8 *base = D_0058BBB0;
  s32 idx = *(s32 *)(arg0 + 0x1350);
  arg1[0x3B] = 0;
  temp_s0 = base + idx * 0xC0;
  if (*(s32 *)(arg1 + 0x20) & 0x1000)
  {
    temp_s3 = *(s16 *)(arg1 + 0x10);
    if (temp_s3 > 0)
    {
      if (evaluate_character_resource_selector(arg0, temp_s3) > 0)
      {
        temp_a1 = D_004E0660 + temp_s3 * 0x28;
        temp_s0[0xB7] = 1;
        *(s16 *)(temp_s0 + 0xBA) = temp_a1[0xF] * 0x64;
        temp_s0[0xB9] = temp_a1[0xE];
      }
    }
    else
    {
      temp_s0[0xB7] = 1;
    }
  }
  var_s3 = 0;
  if (0 < *(s16 *)(arg1 + 0xE))
  {
    var_s0 = arg1;
    do
    {
      func_22E8C0(arg0, *(s32 *)(var_s0 + 0x40));
      var_s3++;
      var_s0 += 4;
    }
    while (var_s3 < *(s16 *)(arg1 + 0xE));
  }
}
