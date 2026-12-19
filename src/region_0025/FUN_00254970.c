#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK flush_pending_render_dma_chain();
M2C_UNK set_render_dispatch_mode();
M2C_UNK set_resource_translation_context();
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00254970(s32 arg0)
{
  s32 temp_a0;
  unsigned int temp_a0_2;
  int temp_a0_3;
  s16 temp_a0_4;
  u16 temp_a0_5;
  s32 temp_a0_6;
  s32 new_var[2];
  u8 *var_s0;
  u8 *var_s3;
  var_s3 = (unsigned char *) (arg0 + 0x30);
  var_s0 = D_0046FDFC;
  if (FUN_0021c2a0(0x80000000) != 0)
  {
    temp_a0 = *((s32 *) (((s8 *) var_s0) + 0xE60));
    D_00470708 = 0;
    D_00470704 = temp_a0;
    D_00470708 = 0;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    D_00470238 = 0;
    set_render_dispatch_mode(1);
    var_s0 = (s16 *) var_s3;
    collect_and_render_records_for_node(*((s32 *) (var_s0 + 4)));
    flush_pending_render_dma_chain();
    collect_and_render_records_for_node(*((s32 *) (((s8 *) var_s3) + 0x18)));
    collect_and_render_records_for_node(*((s32 *) (((s8 *) var_s3) + 0x1C)));
    flush_pending_render_dma_chain();
    temp_a0_2 = *((s32 *) (((s8 *) var_s3) + 8));
    if (temp_a0_2 != 0)
    {
      collect_and_render_records_for_node(temp_a0_2);
    }
    temp_a0_3 = *((s32 *) (((s8 *) var_s3) + 0x14));
    if (temp_a0_3 != 0)
    {
      collect_and_render_records_for_node(temp_a0_3);
    }
    ;
    if ((*((s32 *) (((s8 *) var_s3) + 0x10))) != 0)
    {
      collect_and_render_records_for_node(*((s32 *) (((s8 *) var_s3) + 0x10)));
    }
    if ((*((s32 *) (((s8 *) var_s3) + 0xC))) != 0)
    {
      collect_and_render_records_for_node(*((s32 *) (((s8 *) var_s3) + 0xC)));
    }
    flush_pending_render_dma_chain();
    new_var[1] = 0;
    do
    {
      new_var[0] = 0;
      var_s0 = var_s3;
      loop_11:
      temp_a0_6 = *((s32 *) (((s8 *) var_s0) + 0x20));

      if (temp_a0_6 != 0)
      {
        collect_and_render_records_for_node(temp_a0_6);
      }
      new_var[0] += 1;
      var_s0 += 4;
      if (new_var[0] < 2)
      {
        goto loop_11;
        D_00470238 = 0;
      }
      new_var[1] += 1;
      var_s3 += 8;
    }
    while (new_var[1] < 2);
    set_render_dispatch_mode(0);
  }
}
