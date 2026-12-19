#include "m2c_prelude.h"

void FUN_002e4d60(void *);
s32 acquire_render_record_node(s32, f32);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern u8 D_0046F4B8[];
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void FUN_002e5c20(u8 *);

void FUN_002e5b10(void *arg0)
{
  s8 *s;
  f32 f;
  s32 a;
  s = *(s8 **)((s8 *)arg0 + 0x30);
  *(s32 *)(s + 0xF8) = *(s32 *)(s + 0xF8) + *(s32 *)(s + 0x100);
  *(s32 *)(s + 0xF8) = (u16)*(s32 *)(s + 0xF8);
  FUN_002e4d60(s);
  f = *(f32 *)(s + 0x108) - D_004703BC;
  *(f32 *)(s + 0x108) = f;
  if (f <= 0.0f)
  {
    *(s16 *)(*(s8 **)(s + 0x114) + 0x34) = *(s16 *)(s + 0xF0);
    *(s8 *)(s + 0xCE) = 0;
    a = *(s32 *)(s + 4);
    D_00470704 = a;
    D_0047070C = 0x7000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x7000);
    D_00470238 = 0;
    a = *(s32 *)(s + 0x20);
    if (a != 0)
      collect_render_node_graph(a, 0);
    *(s32 *)(s + 0x20) = acquire_render_record_node(
      (*(s32 **)(*(s8 **)(s + 0) + 0x1C))[D_0046F4B8[*(s16 *)(s + 0xF0)]], 0.0f);
    *(s8 *)(s + 0xF4) = 2;
    *(s32 *)(s + 0xF8) = *(s32 *)(s + 0xFC);
    *(void (**)(u8 *))((s8 *)arg0 + 0x1C) = (FUN_002e5c20 == 0) ? 0 : FUN_002e5c20;
  }
}
