#include "m2c_prelude.h"

s32 FUN_0021c2a0(s32);
void advance_render_animation_node(s32, f32);
void collect_and_render_records_for_node(s32);
void retire_tcb_record(void *);
void set_resource_translation_context(s32, s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;

typedef struct { f32 f; s32 n; } S;

void FUN_00259bb0(void *arg0)
{
  u8 *s1 = D_0046FDFC;
  S *s0 = (S *)((u8 *)arg0 + 0x30);
  s32 v;
  s32 a;
  if (FUN_0021c2a0(0x80000000) != 0)
  {
    v = 0;
    if (D_00470570 != 0)
      v = *(s8 *)(D_00470570 + 0x8975);
    if (v != 1)
    {
      if (s0->n != 0)
        collect_and_render_records_for_node(s0->n);
    }
  }
  if (D_00470570 != 0)
    v = *(s32 *)(D_00470570 + 0x88EC);
  else
    v = 0;
  if (v == 0)
  {
    s0->f = s0->f + D_00470710;
    a = *(s32 *)(s1 + 0xE60);
    D_00470704 = a;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x04000000);
    D_00470238 = 0;
    advance_render_animation_node(s0->n, 1.0f);
    if (!(s0->f < 80.0f))
      retire_tcb_record(arg0);
  }
}
