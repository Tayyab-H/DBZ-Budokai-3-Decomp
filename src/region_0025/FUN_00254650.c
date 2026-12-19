#include "m2c_prelude.h"

s32 FUN_0021c2a0();
void collect_and_render_records_for_node(s32);
void flush_pending_render_dma_chain(void);
void set_render_dispatch_mode(s32);
void set_resource_translation_context(s32, s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00254650(s32 arg0)
{
  u8 *t1 = D_0046FDFC;
  s32 *s0 = (s32 *)(arg0 + 0x30);
  s32 i, j;
  s32 *row;
  s32 *p;
  s32 a;
  if (FUN_0021c2a0(0x80000000) != 0)
  {
    a = *(s32 *)(t1 + 0xE60);
    D_00470704 = a;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x04000000);
    D_00470238 = 0;
    set_render_dispatch_mode(1);
    collect_and_render_records_for_node(s0[1]);
    flush_pending_render_dma_chain();
    if (s0[6] != 0) collect_and_render_records_for_node(s0[6]);
    if (s0[7] != 0) collect_and_render_records_for_node(s0[7]);
    flush_pending_render_dma_chain();
    for (i = 0, row = s0; i < 2; i++)
    {
      for (j = 0, p = row; j < 2; j++)
      {
        if (p[8] != 0) collect_and_render_records_for_node(p[8]);
        p++;
      }
      row += 2;
    }
    flush_pending_render_dma_chain();
    if (s0[12] != 0) collect_and_render_records_for_node(s0[12]);
    if (s0[13] != 0) collect_and_render_records_for_node(s0[13]);
    set_render_dispatch_mode(0);
  }
}
