#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_002f0bc0();
M2C_UNK append_render_queue_record();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;

void FUN_002f0fd0(u8 *arg0)
{
  f32 temp_f1;
  s32 temp_a0;
  s32 var_s2;
  u8 var_v1;
  u8 *temp_s1;
  u8 *var_s0;
  u8 *var_s1;
  s8 *new_var;
  var_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  new_var = (s8 *) var_s0;
  temp_f1 = *((f32 *) (new_var + 0x118));
  if (!(temp_f1 <= 0.0f))
  {
    *((f32 *) (((s8 *) var_s0) + 0x118)) = (f32) (temp_f1 - D_004703BC);
    temp_s1 = D_0047096C;
    flush_render_queue_records();
    FUN_00133b50(0, 0);
    temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0x10));
    D_00470704 = temp_a0;
    D_0047070C = 0x5000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x5000);
    D_00470238 = 0;
    FUN_002f0bc0(var_s0);
    var_s2 = 0;
    if (((s32) (*((u8 *) (new_var + 0x170)))) < 5)
    {
      var_s1 = var_s0;
      do
      {
        if ((*((u16 *) (((s8 *) var_s0) + 0x128))) != 0xFFFF)
        {
          append_render_queue_record(*((s32 *) (((s8 *) var_s1) + 4)));
        }
        var_s2 += 1;
        var_s0 += 2;
        var_s1 += 4;
      }
      while (var_s2 < 0x24);
    }
    flush_render_queue_records();
    FUN_00133b50(0, 0);
    return;
  }
  *((f32 *) (((s8 *) var_s0) + 0x118)) = 0.0f;
  if ((*((u8 *) (((s8 *) var_s0) + 0x172))) != 0)
  {
    *(((s8 *) var_s0) + 0x170) = 6;
  }
  else
  {
    *(((s8 *) var_s0) + 0x170) = 7;
  }
  *((s32 *) (((s8 *) arg0) + 0x1C)) = 0;
}

