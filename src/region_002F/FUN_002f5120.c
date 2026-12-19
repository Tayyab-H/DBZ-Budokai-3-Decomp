#include "m2c_prelude.h"

void advance_render_animation_node(s32 a, f32 t);
M2C_UNK FUN_00133b50();
M2C_UNK append_render_queue_record();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470970;
extern void FUN_002f4f70();

typedef struct tcb_record tcb_record;

void FUN_002f5120(tcb_record *record)
{
  u8 *arg0 = (u8 *)record;
  M2C_UNK *var_v1;
  f32 temp_f1;
  s32 temp_a0;
  s8 *new_var;
  s32 temp_a0_2;
  s32 temp_s0_2;
  s32 var_s2;
  u8 *temp_s0;
  u8 *temp_s3;
  u8 *var_s0;
  u8 *var_s1;
  temp_s3 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s0 = D_00470970;
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x6000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) D_00470970) + 0xC));
  D_00470704 = temp_a0_2;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x6000);
  D_00470238 = 0;
  temp_s0_2 = *((s32 *) (((s8 *) temp_s3) + 0));
  if (temp_s0_2 != 0)
  {
    advance_render_animation_node(temp_s0_2, 1.0f);
    collect_render_queue_records(temp_s0_2);
  }
  var_s2 = 0;
  new_var = (s8 *) temp_s3;
  if ((*((s16 *) (new_var + 0xC0))) == 2)
  {
    var_s0 = temp_s3;
    var_s1 = temp_s3;
    do
    {
      if ((*((u16 *) (var_s0 + 0xC2))) != 0xFFFF)
      {
        append_render_queue_record(*((s32 *) (var_s1 + 4)));
      }
      var_s2 += 1;
      var_s0 += 2;
      var_s1 += 4;
    }
    while (var_s2 < 0x24);
  }
  flush_render_queue_records();
  temp_f1 = (*((f32 *) (new_var + 0xBC))) - D_004703BC;
  var_v1 = (void *) 0;
  *((f32 *) (new_var + 0xBC)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((s16 *) (new_var + 0xC0)) = 2;
    var_v1 = (&FUN_002f4f70 == 0) ? (M2C_UNK *) 0 : (M2C_UNK *) &FUN_002f4f70;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}
