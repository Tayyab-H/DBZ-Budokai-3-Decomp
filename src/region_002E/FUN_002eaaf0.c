#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, s32, f32);
void advance_render_animation_node(s32, f32);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s8 D_00457440[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470958;

void FUN_002eaaf0(void)
{
  u8 *g;
  u8 *s0;
  u8 *v;
  u8 *n;
  u8 *v1;
  s32 s1, s3, s2, a1, a0;
  g = D_00470958;
  *(s32 *)(g + 0xC) = 0;
  s1 = *(s32 *)(g + 0xC);
  s0 = D_00470958;
  v = *(u8 **)(g + 0x18);
  s2 = *(s8 *)(v + 2);
  s3 = *(s8 *)(v + 1);
  if (*(s32 *)(s0 + 4) != 0) {
    collect_render_node_graph(*(s32 *)(s0 + 4), 1);
    *(s32 *)(s0 + 4) = 0;
  }
  a1 = s2 + s3 * 8;
  n = *(u8 **)(s0 + 0x4C);
  v1 = (u8 *)((s32 *)s0 + s2);
  if (0.75f * (f32)((s32 *)(s0 + 0x28))[s2] < (f32)*(s16 *)(n + 0x10) ||
      0.75f * (f32)((s32 *)(s0 + 0x38))[s2] < (f32)*(s16 *)(n + 0x12)) {
    a1 += 4;
  }
  *(s32 *)(s0 + 4) = acquire_render_record_node(
      *(s32 *)(*(s32 *)(*(u8 **)(s0 + 0x50) + 0x1C) + (D_00457440[a1] + s1) * 4), a1, 0.0f);
  a0 = *(s32 *)(s0 + 0x54);
  D_00470704 = a0;
  D_0047070C = 0x05000000;
  D_00470708 = 0;
  set_resource_translation_context(a0, 0x05000000);
  D_00470238 = 0;
  advance_render_animation_node(*(s32 *)(s0 + 4), 0.0f);
}
