#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_002f0bc0();
s32 acquire_render_record_node(s32, f32);
M2C_UNK append_render_queue_record();
M2C_UNK collect_render_node_graph();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;
extern void FUN_002f1770();

static inline M2C_UNK *pick_cb(M2C_UNK *f)
{
  if (f == 0)
  {
    return 0;
  }
  return f;
}

void FUN_002f21b0(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s8 *new_var;
  int var_s2;
  u8 *temp_s0;
  u8 *temp_s0_2;
  u8 *temp_s3;
  u8 *var_s1;
  u8 *var_s0;
  temp_s3 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s0 = D_0047096C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x10));
  D_00470704 = temp_a0;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x5000);
  D_00470238 = 0;
  FUN_002f0bc0(temp_s3);
  var_s2 = 0;
  new_var = (s8 *) temp_s3;
  if (((s32) (*((u8 *) (((s8 *) temp_s3) + 0x170)))) < 5)
  {
    var_s1 = temp_s3;
    var_s0 = temp_s3;
    do
    {
      if ((*((u16 *) (((s8 *) var_s1) + 0x128))) != 0xFFFF)
      {
        append_render_queue_record(*((s32 *) (((s8 *) var_s0) + 4)));
      }
      var_s2 += 1;
      var_s1 += 2;
      var_s0 += 4;
    }
    while (var_s2 < 0x24);
  }
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_f1 = (*((f32 *) (((s8 *) temp_s3) + 0x118))) - D_004703BC;
  *((f32 *) (new_var + 0x118)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    temp_s0_2 = D_0047096C;
    temp_a0_2 = *((s32 *) (((s8 *) temp_s0_2) + 0x10));
    D_00470704 = temp_a0_2;
    D_0047070C = 0x5000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_2, 0x5000);
    D_00470238 = 0;
    temp_a0_3 = *((s32 *) (new_var + 0x98));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
    }
    *((s32 *) (new_var + 0x98)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s0_2 + 0xC))) + 0x1C))) + 0x108)), 0.0f);
    temp_a0_4 = *((s32 *) (new_var + 0x9C));
    if (temp_a0_4 != 0)
    {
      collect_render_node_graph(temp_a0_4, 1);
    }
    *((s32 *) (new_var + 0x9C)) = acquire_render_record_node(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s0_2) + 0xC)))) + 0x1C)))) + 0x10)), 0.0f);
    *((u8 *) (new_var + 0x170)) = 2U;
    ((struct { u8 pad[0x1C]; M2C_UNK *cb; } *) arg0)->cb = pick_cb(&FUN_002f1770);
  }
}





