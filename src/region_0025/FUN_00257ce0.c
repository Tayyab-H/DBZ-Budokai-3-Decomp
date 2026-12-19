#include "m2c_prelude.h"

s32 FUN_0021c2a0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK flush_pending_render_dma_chain();
M2C_UNK set_render_dispatch_mode();
M2C_UNK set_resource_translation_context();
extern void *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00257ce0(s32 arg0)
{
  s32 temp_a0;
  void *temp_s1;
  void *temp_s0;
  temp_s1 = D_0046FDFC;
  temp_s0 = (void *) (arg0 + 0x30);
  if (FUN_0021c2a0(0x80000000) != 0)
  {
    temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0xE60));
    D_00470708 = 0;
    D_00470704 = temp_a0;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    D_00470238 = 0;
    set_render_dispatch_mode(1);
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 4)));
    flush_pending_render_dma_chain();
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 0x18)));
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 0x1C)));
    flush_pending_render_dma_chain();
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 8)));
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 0x14)));
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 0x10)));
    collect_and_render_records_for_node(*((s32 *) (((s8 *) temp_s0) + 0xC)));
    set_render_dispatch_mode(0);
  }
}



