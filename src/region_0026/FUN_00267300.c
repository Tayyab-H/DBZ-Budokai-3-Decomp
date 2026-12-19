#include "m2c_prelude.h"

M2C_UNK initialize_mode_render_state();
s32 initialize_resource_descriptor();
M2C_UNK set_render_runtime_word_00470714();
M2C_UNK set_resource_translation_context();
extern M2C_UNK D_001A4CF0[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern M2C_UNK *D_0047CAA0[];
extern s32 D_00495718[];
extern s32 D_00495758[];
extern s16 D_004E05F8[];

void FUN_00267300(u8 *arg0)
{
  s32 temp_a0;
  s32 var_a0;
  u8 *var_v1;
  if ((*D_004E05F8) != 0)
  {
    set_render_runtime_word_00470714(1);
  }
  else
  {
    set_render_runtime_word_00470714(0);
  }
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  var_a0 = 0;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  var_v1 = arg0;
  do
  {
    *((s32 *) (((s8 *) var_v1) + 0x14)) = 0;
    *((s32 *) (((s8 *) var_v1) + 0x18)) = 0;
    var_a0 += 6;
    *((s32 *) (((s8 *) var_v1) + 0x1C)) = 0;
    *((s32 *) (((s8 *) var_v1) + 0x20)) = 0;
    *((s32 *) (((s8 *) var_v1) + 0x24)) = 0;
    *((s32 *) (((s8 *) var_v1) + 0x28)) = 0;
    var_v1 += 0x18;
  }
  while (var_a0 < 0xC);
  *((s32 *) (((s8 *) arg0) + 0x44)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x48)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x4C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x50)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x54)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x58)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x5C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x60)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x64)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x68)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x6C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x70)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x74)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x78)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x7C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x80)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x84)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x88)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x8C)) = initialize_resource_descriptor(*((s32 *) (((s8 *) arg0) + 8)), 0);
  D_0047CAA0[0] = &(*D_001A4CF0);
  *D_00495718 = 0;
  *D_00495758 = 0;
  initialize_mode_render_state();
}

