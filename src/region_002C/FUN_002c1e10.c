#include "dialog_tcb.h"
#include "tcb_scheduler.h"

M2C_UNK FUN_00133b50();
s64 FUN_0027dab0();
M2C_UNK FUN_0027e120();
M2C_UNK FUN_002c0860();
void advance_render_animation_node(s32 node, float step);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002c2470(tcb_record *);

void FUN_002c1e10(u8 *arg0)
{
  s8 *new_var2;
  s8 *new_var;
  void (*var_v1)(tcb_record *);
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  int new_var5;
  s32 temp_s2;
  s32 new_var4;
  u8 temp_v1;
  u8 *temp_s0;
  s32 *new_var3;
  u8 *temp_v0;
  s32 offset;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  new_var2 = (s8 *) temp_s0;
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (new_var2 + 4));
  D_00470704 = temp_a0_2;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  D_00470238 = 0;
  ;
  new_var4 = *((s32 *) (new_var2 + 8));
  new_var3 = &(*((s32 *) (new_var2 + 8)));
  if ((*((s32 *) (new_var2 + 8))) != 0)
  {
    advance_render_animation_node(new_var4, 1.0f);
    collect_render_queue_records(new_var4);
  }
  FUN_002c0860(temp_s0);
  flush_render_queue_records();
  new_var = (s8 *) temp_s0;
  FUN_00133b50(0, 0);
  if ((((s64) (FUN_0027dab0(*((u8 **) (new_var + 0xA0))) << 0x38)) >> 0x38) >= 7)
  {
    FUN_0027e120(*((u8 **) (new_var + 0xA0)));
    *((u8 **) (new_var2 + 0xA0)) = 0;
    temp_v0 = (u16 *) (new_var2 + 0xB2);
    *((u8 *) (new_var + 0xB2)) = (u8) ((*temp_v0) - 1);
    temp_v0 = (u8 *) ((*((u8 *) (new_var + 0xB2))) * 0xC);
    temp_v0 += (s32) temp_s0;
    temp_a0_3 = *((s32 *) (((s8 *) temp_v0) + 0x44));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
      *((s32 *) (((s8 *) temp_v0) + 0x44)) = 0;
    }
    temp_v1 = *((u8 *) (new_var + 0xB2));
    new_var5 = temp_v1 * 2;
    *((u8 **) (new_var + 0xA0)) = FUN_0027e2d0(3, 6, (temp_v1 + 1) & 0xFF, (s8) temp_v1, *((u8 *) ((new_var5 + ((s32) temp_s0)) + 0xB4)), 0, 0, 3);
    *((s8 *) (((s8 *) temp_s0) + 0xAF)) = 0xB;
    *((s32 *) (new_var2 + 0xC4)) = 0x42700000;
    var_v1 = &FUN_002c2470;
    if ((&FUN_002c2470) == ((void *) 0))
    {
      var_v1 = 0;
    }
    *((s32 *) (((s8 *) arg0) + 0x1C)) = (s32)var_v1;
  }
}




