#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
M2C_UNK collect_render_node_graph(s32, s32);

void FUN_002e5260(u8 *arg0)
{
  s16 var_s5;
  u8 *temp_s4;
  s32 var_s3;
  s32 var_s1;
  u8 *var_s0;
  u8 *var_s2;
  s32 temp_s7;
  s32 temp_a0;
  var_s5 = 0;
  var_s1 = 0;
  temp_s7 = 0x10000 / ((s32) (*((u8 *) (arg0 + 0xf3))));
  {
    u8 *p = arg0;
    do
    {
      var_s2 = p + 0x30;
      temp_a0 = *((s32 *) var_s2);
      if (temp_a0 != 0)
      {
        collect_render_node_graph(temp_a0, 0);
        *((s32 *) var_s2) = 0;
      }
      var_s1 += 1;
      p += 0xC;
    }
    while (var_s1 < 0xD);
  }
  var_s3 = 0;
  if (var_s3 < ((s32) (*((u8 *) (arg0 + 0xf3)))))
  {
    var_s0 = arg0;
    var_s1 = 0;
    var_s2 = arg0;
    do
    {
      temp_s4 = var_s0 + 0x30;
      *((s32 *) temp_s4) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) arg0)) + 0x1C))) + 0x130)), 0.0f);
      *((s32 *) (temp_s4 + 4)) = var_s1;
      *((s16 *) (temp_s4 + 8)) = *((s16 *) (var_s2 + 0xd6));
      if ((*((s16 *) (temp_s4 + 8))) == (*((s16 *) (arg0 + 0xf0))))
      {
        var_s5 = (s16) var_s3;
      }
      var_s3 += 1;
      var_s0 += 12;
      var_s1 += temp_s7;
      var_s2 += 0x2;
    }
    while (var_s3 < ((s32) (*((u8 *) (arg0 + 0xf3)))));
  }
  *((s8 *) (arg0 + 0xf2)) = (s8) var_s5;
  *((s32 *) (arg0 + 0xf8)) = *((u16 *) ((arg0 + (var_s5 * 0xC)) + 0x34));
}

