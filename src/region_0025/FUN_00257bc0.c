#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00257bc0(s32 arg0)
{
  void *temp_s1;
  int new_var;
  s32 temp_a0;
  temp_s1 = D_0046FDFC;
  new_var = arg0 + 0x30;
  if (FUN_0021c2a0(0x80000000) != 0)
  {
    temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0xE60));
    D_00470704 = temp_a0;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    D_00470238 = 0;
    D_00470238 = 0;
    collect_and_render_records_for_node(*((s32 *) (((s8 *) new_var) + 4)));
  }
}



