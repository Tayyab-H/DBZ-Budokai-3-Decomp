#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00257da0(s32 arg0)
{
  s32 temp_a0;
  void *temp_s1;
  s32 temp_a0_2;
  s32 temp_a0_3;
  void *temp_s0;
  temp_s1 = D_0046FDFC;
  temp_s0 = (void *) (arg0 + 0x30);
  if (FUN_0021c2a0(0x80000000) != 0)
  {
    temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0xE60));
    D_00470704 = temp_a0;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    D_00470238 = 0;
    D_00470238 = 0;
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 4)));
    temp_a0_2 = *((s32 *) (((s8 *) temp_s0) + 0x30));
    if (temp_a0_2 != 0)
    {
      collect_and_render_records_for_node(temp_a0_2);
    }
    temp_a0_3 = *((s32 *) (((s8 *) temp_s0) + 0x34));
    if (temp_a0_3 != 0)
    {
      collect_and_render_records_for_node(temp_a0_3);
    }
  }
}



