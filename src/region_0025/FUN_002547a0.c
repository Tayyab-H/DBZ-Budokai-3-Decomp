#include "m2c_prelude.h"
s32 FUN_0021c2a0();
void collect_and_render_records_for_node(s32);
s32 find_character_animation_scale_key_index(s32);
void flush_pending_render_dma_chain(void);
void prepare_and_render_timeline_record(s32, float);
void set_render_dispatch_mode(s32);
void set_resource_translation_context(s32,s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_0058D4F4 __attribute__((section(".data")));
static inline s32 getstate(void)
{
  u8 *q = D_0058D4F4;
  u8 *r;
  u16 x,y;
  if (q == 0) return -2;
  r=q+0x30;
  if (*(s32 *)(q+0x34) == 1) return -1;
  y=*(u16 *)(r+0x1E);
  if (y == 0) return 1;
  x=*(u16 *)(r+0x1C);
  if (x == y || x == 0) return 0;
  return 1;
}
void FUN_002547a0(u8 *arg0)
{
  s32 i;
  s32 j;
  s32 *row;
  s32 *p;
  u8 *ctx;
  s32 *base;
  u8 *obj;
  s32 a, state, key;
  u8 *q;
  u16 x,y;
  base = (s32 *)(arg0+0x30);
  obj = *(u8 **)(arg0+0x30);
  ctx = D_0046FDFC;
  if (FUN_0021c2a0(0x80000000) != 0) {
    a = *(s32 *)(ctx + 0xE60);
    D_00470704 = a;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(a,0x04000000);
    D_00470238 = 0;
    set_render_dispatch_mode(1);
    collect_and_render_records_for_node(base[1]);
    flush_pending_render_dma_chain();
    for (i=0,row=base;i<2;i++) {
      for (j=0,p=row;j<2;j++) {
        if (p[8] != 0) collect_and_render_records_for_node(p[8]);
        p++;
      }
      row+=2;
    }
    set_render_dispatch_mode(0);
    state=getstate();
    if(state==1) {
      key=(find_character_animation_scale_key_index(*(s16 *)(obj+0x20))&1) ? 0xB2:0xB1;
    } else {
      key=(find_character_animation_scale_key_index(*(s16 *)(obj+0x22))&1) ? 0xB4:0xB3;
    }
    prepare_and_render_timeline_record((*(s32 **)(*(u8 **)(ctx+0xE68)+0x1C))[key],*(float *)(obj+8));
    collect_and_render_records_for_node(base[12]);
  }
}
