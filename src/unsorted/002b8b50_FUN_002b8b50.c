#include "m2c_prelude.h"

M2C_UNK FUN_002b7690();
M2C_UNK FUN_002b7930();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047090C;
extern s8 D_004B4BEA[];
extern void FUN_002b89e0();

void FUN_002b8b50(u8 *arg0)
{
  u8 *var_v1;
  f32 temp_f1;
  s32 temp_a0;
  s8 *new_var2;
  u8 *temp_s0;
  s8 *new_var;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) D_0047090C) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  FUN_002b7690(temp_s0);
  flush_render_queue_records();
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x68))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s0) + 0x68)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    new_var = (s8 *) arg0;
    *((s8 *) (((s8 *) temp_s0) + 0x5E)) = 0;
    new_var = new_var + 0x1C;
    new_var2 = (s8 *) temp_s0;
    temp_a0 = *D_004B4BEA;
    *((s8 *) (new_var2 + 0x5F)) = (s8) (*D_004B4BEA);
    *((f32 *) (new_var2 + 0x68)) = 35.0f;
    *((s8 *) (new_var2 + 0x5D)) = 3;
    *((s8 *) (new_var2 + 0x61)) = 7;
    FUN_002b7930(temp_s0, 0x420C0000, temp_a0);
    var_v1 = (u8 *)FUN_002b89e0;
    *(u8 **)(arg0 + 0x1C) = var_v1 == 0 ? 0 : var_v1;
  }
}
