#include "m2c_prelude.h"
M2C_UNK FUN_00133b50();
M2C_UNK FUN_002bd510();
M2C_UNK FUN_002bfd90();
M2C_UNK FUN_002f0bc0();
M2C_UNK FUN_002f3f50();
s64 FUN_002f3f80();
M2C_UNK FUN_002f3fa0();
s32 FUN_002f4b20();
M2C_UNK append_render_queue_record();
s32 build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;
extern void FUN_002f0fd0();
extern void FUN_002f1300();

void FUN_002f10f0(u8 *arg0)
{
  M2C_UNK *var_v0;
  M2C_UNK *var_v0_2;
  s32 temp_a0;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s64 temp_a0_2;
  u8 *temp_s0;
  u8 *temp_s0_2;
  u8 *temp_s1;
  u8 *temp_s3;
  s32 var_s2;
  u8 *var_s1;
  u8 *var_s0;
  temp_s3 = *((u8 **)(arg0 + 0x30));
  temp_s0 = D_0047096C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *)(temp_s0 + 0x10));
  D_00470704 = temp_a0;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x5000);
  D_00470238 = 0;
  FUN_002f0bc0(temp_s3);
  var_s2 = 0;
  if ((s32)temp_s3[0x170] < 5) {
    var_s1 = temp_s3;
    var_s0 = temp_s3;
    do {
      if (*((u16 *)(var_s1 + 0x128)) != 0xFFFF)
        append_render_queue_record(*((s32 *)(var_s0 + 4)));
      var_s2 += 1;
      var_s1 += 2;
      var_s0 += 4;
    } while (var_s2 < 0x24);
  }
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0_2 = (FUN_002f3f80(*((s32 *)(temp_s3 + 0x114))) << 48) >> 48;
  switch (temp_a0_2) {
    case 6:
      FUN_002f3f50(*((s32 *)(temp_s3 + 0x114)), temp_s3 + 0xCC);
      temp_s0_2 = D_0047096C;
      temp_s1 = *((u8 **)(arg0 + 0x30));
      temp_a0_3 = *((s32 *)(temp_s0_2 + 0x10));
      D_00470704 = temp_a0_3;
      D_0047070C = 0x5000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0_3, 0x5000);
      D_00470238 = 0;
      temp_a0_4 = *((s32 *)temp_s1);
      if (temp_a0_4 != 0)
        collect_render_node_graph(temp_a0_4, 1);
      *((s32 *)temp_s1) = build_render_node_from_source(*((s32 *)(*((u8 **)(*((u8 **)(temp_s0_2 + 0xC)) + 0x14)) + 4)), 0.0f);
      temp_a0_5 = *((s32 *)(temp_s1 + 0x98));
      if (temp_a0_5 != 0) {
        collect_render_node_graph(temp_a0_5, 1);
        *((s32 *)(temp_s1 + 0x98)) = 0;
      }
      temp_a0_6 = *((s32 *)(temp_s1 + 0x9C));
      if (temp_a0_6 != 0) {
        collect_render_node_graph(temp_a0_6, 1);
        *((s32 *)(temp_s1 + 0x9C)) = 0;
      }
      FUN_002bd510();
      FUN_002bfd90();
      var_v0 = &FUN_002f0fd0;
      if (var_v0 == (void *)0) var_v0 = 0;
      else var_v0 = &FUN_002f0fd0;
      *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
      break;
    case 7:
      *((s32 *)(temp_s3 + 0x110)) = FUN_002f4b20(4);
      var_v0_2 = &FUN_002f1300;
      if (&FUN_002f1300 == (void *)0) var_v0_2 = (void *)0;
      *((M2C_UNK **)(arg0 + 0x1C)) = var_v0_2;
      break;
    default:
      return;
  }
  FUN_002f3fa0(*((s32 *)(temp_s3 + 0x114)));
  *((s32 *)(temp_s3 + 0x114)) = 0;
}
