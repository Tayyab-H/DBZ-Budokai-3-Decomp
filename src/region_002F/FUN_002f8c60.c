#include "wheel_position.h"

s32 acquire_render_record_node(s32, float);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002f8c60(u8 *arg0)
{
  s8 *new_var7;
  s32 temp_a0;
  u8 *new_var3;
  s32 temp_a0_2;
  s32 temp_a0_3;
  long new_var2;
  s8 *new_var;
  s8 *new_var5;
  s8 *new_var4;
  int var_s1;
  s32 var_s2;
  u8 *var_s0;
  unsigned int temp_a1;
  u8 *temp_s2;
  u8 *temp_s3;
  u8 *new_var6[2];
  u8 *var_s1_2;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    temp_a0 = *(s32 *)(var_s0 + 0x3C);
    temp_s2 = var_s0 + 0x38;
    new_var4 = (s8 *)temp_s2;
    if (temp_a0 != 0)
    {
      collect_render_node_graph(temp_a0, 1);
      *(s32 *)(new_var4 + 4) = 0;
    }
    temp_a0_2 = *(s32 *)(new_var4 + 8);
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
      *(s32 *)(new_var4 + 8) = 0;
    }
    var_s1 += 1;
    var_s0 += 0x1C;
  }
  while (var_s1 < 0x27);
  temp_a1 = *(u16 *)(arg0 + 0xE);
  temp_s3 = arg0;
  temp_a0_3 = *(s32 *)(temp_s3 + 4);
  D_00470704 = temp_a0_3;
  D_0047070C = (s32)temp_a1;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_3, temp_a1);
  D_00470238 = 0;
  var_s2 = 0;
  if (0 < *(s8 *)(temp_s3 + 0xC))
  {
    var_s1_2 = (new_var6[0] = temp_s3);
    new_var3 = temp_s3;
    new_var6[0] = temp_s3;
    new_var7 = (s8 *)new_var3;
    do
    {
      temp_s3 = var_s1_2 + 0x47C;
      new_var2 = *(s8 *)(new_var6[0] + 0x3A);
      new_var5 = (s8 *)temp_s3;
      *(s16 *)(new_var6[0] + 0x38) = 1;
      new_var6[1] = new_var6[0] + 0x38;
      if (*(s32 *)(new_var6[0] + 0x3C) == 0)
      {
        *(s32 *)(new_var6[1] + 4) = acquire_render_record_node(
          *(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x1C) + (s32)(s8)new_var2 * 4 + 0xF4), 0.0f);
      }
      new_var = (s8 *)new_var6[1];
      if (*(s32 *)(new_var6[1] + 8) == 0)
      {
        *(s32 *)(new_var + 8) = acquire_render_record_node(
          *(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x1C) + 0x240), 0.0f);
      }
      *(s8 *)(new_var + 0xC) = var_s2;
      *(s16 *)(new_var + 0xE) = 0;
      *(s32 *)(new_var + 0x10) = *(s32 *)(new_var5 + 4);
      *(s8 *)(new_var + 0xD) = (s8)*(s16 *)(new_var5 + 2);
      FUN_002f8860((WheelPosition *)new_var6[1], *(s8 *)(arg0 + 9));
      var_s1_2 += 8;
      var_s2 += 1;
      new_var6[0] += 0x1C;
    }
    while (var_s2 < *(s8 *)(new_var7 + 0xC));
  }
}
