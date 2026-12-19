#include "m2c_prelude.h"

s32 build_render_node_from_source(s32 a, float b);
s32 register_tcb(void *a, void *b, s32 c, s32 d, s32 e, void *f);
void set_resource_translation_context(s32 a, s32 b);
extern u8 *D_0046FDFC;
extern u8 D_0046F5D0[];
extern u8 D_0046F5E0[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_005C9F10[];
extern s32 D_005C9F14[];
extern s32 D_005C9F68[];
extern s32 D_005C9F70[];
extern f32 D_005C9F74[];
extern f32 D_005C9F78[];
extern void FUN_002e94c0();
extern void FUN_002e95c0();
extern void FUN_002e9600();

void FUN_002e97e0(void)
{
  u8 *p = D_0046FDFC;
  s32 *q;
  s32 a;
  D_005C9F10[0] = register_tcb(FUN_002e9600, FUN_002e95c0, 0x5410, 0x1000, 0x2000000, D_0046F5D0);
  q = (s32 *)(D_005C9F10[0] + 0x30);
  *q = register_tcb(FUN_002e94c0, 0, 0x3A40, 0x1000, 0x2000008, D_0046F5E0);
  a = *(s32 *)(p + 0xE64);
  D_00470704 = a;
  D_0047070C = 0x04001000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x04001000);
  D_00470238 = 0;
  D_005C9F68[0] = build_render_node_from_source(**(s32 **)(*(u8 **)(p + 0xE6C) + 0x14), 0.0f);
  D_005C9F14[0] = 1;
  D_005C9F74[0] = 300.0f;
  D_005C9F78[0] = 416.0f;
  D_005C9F70[0] = 0xA;
}
