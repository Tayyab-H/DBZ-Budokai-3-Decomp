#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern M2C_UNK D_004573C0[];
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_005C9F60[];
extern s32 D_005C9F64[];
extern s32 D_005C9F6C[];

void FUN_002e9970(s32 arg0, s32 arg1)
{
  s32 temp_a0;
  s32 temp_v1;
  s32 var_s0;
  M2C_UNK new_var3;
  u8 *temp_s4;
  s8 *new_var2;
  s32 var_s2;
  u8 *temp_s3;
  int new_var;
  u8 *var_s1;
  unsigned short new_var4;
  new_var3 = *((M2C_UNK *) (((s8 *) D_004573C0) + ((var_s2 = arg0) * 4)));
  var_s2 = 0;
  var_s1 = (void *) var_s2;
  temp_s4 = D_0046FDFC;
  temp_a0 = 0;
  var_s0 = (8 * arg1) * 2;
  temp_s3 = (unsigned char *) (new_var3 + var_s0);
  var_s0 = temp_a0;
  if ((*((s32 *) (((s8 *) temp_s3) + 0))) != (-1))
  {
    if ((*D_005C9F6C) != 0)
    {
      collect_render_node_graph(*D_005C9F6C, 1);
    }
    new_var2 = (s8 *) temp_s3;
    temp_v1 = *((s32 *) (new_var2 + temp_a0));
    switch (temp_v1)
    {
      case 0:
        var_s1 = *((u8 **) (((s8 *) temp_s4) + 0xE68));
        var_s2 = *((s32 *) (((s8 *) temp_s4) + 0xE60));
        var_s0 = 0x04000000;
        break;

      case 1:
        var_s1 = *((u8 **) (((s8 *) temp_s4) + 0xE88));
        var_s2 = *((s32 *) (((s8 *) temp_s4) + 0xE84));
        var_s0 = 0x04010000;
        break;

      D_00470708 = temp_a0;
      case 2:
        var_s1 = *((u8 **) (((s8 *) temp_s4) + 0xE6C));
        var_s0 = 0x04001000;
        var_s2 = *((s32 *) (((s8 *) temp_s4) + 0xE64));
        break;

    }

    D_00470704 = var_s2;
    D_00470708 = 0;
    D_0047070C = var_s0;
    set_resource_translation_context(var_s2, var_s0);
    var_s2 = temp_a0;
    D_00470238 = 0;
    temp_a0 = *((s32 *) (new_var2 + 4));
    switch (temp_a0)
    {
      case 0:
        *D_005C9F6C = build_render_node_from_source(*((s32 *) ((*((s32 *) (((s8 *) var_s1) + 0x14))) + ((*((s32 *) (((s8 *) temp_s3) + 8))) * 4))), 0.0f);
        break;

      case 1:
        *D_005C9F6C = acquire_render_record_node(*((s32 *) ((*((s32 *) (((s8 *) var_s1) + 0x1C))) + ((*((s32 *) (new_var2 + 8))) * 4))), 0.0f);
        break;

    }

    *D_005C9F60 = arg0;
    *D_005C9F64 = arg1;
  }
}








