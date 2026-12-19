#include "m2c_prelude.h"

s32 FUN_0021c280(s32);
s32 FUN_0021c2a0(s32);
void collect_and_render_records_for_node(s32);
void set_resource_translation_context();
typedef struct { s16 a; s16 pad[5]; } E12;
extern E12 D_0046A982[];
extern void (*D_0046AB70[])(s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_0058BEB0[];

void FUN_00238200(u8 *arg0)
{
  s32 *s1 = (s32 *)(arg0 + 0x30);
  u8 *s0;
  s32 idx;
  s32 a0, a1;
  s0 = D_0046FDFC;
  if (*(s8 *)(D_00470570 + 0x8975) == 1) return;
  if (*s1 < 0x14) {
    if (FUN_0021c280(0x10) == 0) return;
  } else {
    if (FUN_0021c2a0(0x10) == 0) return;
  }
  idx = *s1;
  if (D_0046AB70[idx] != 0) {
    D_0046AB70[idx](D_0058BEB0[idx] + 0x30);
    return;
  }
  if (s1[1] == 0) return;
  a0 = 0;
  a1 = 0;
  switch (D_0046A982[idx].a) {
  case 0:
    a0 = *(s32 *)(s0 + 0xED0);
    a1 = 0x04030000;
    break;
  case 1:
    a0 = *(s32 *)(s0 + 0xE84);
    a1 = 0x04010000;
    break;
  }
  D_00470704 = a0;
  D_0047070C = a1;
  D_00470708 = 0;
  set_resource_translation_context(a0, a1);
  D_00470238 = 0;
  collect_and_render_records_for_node(s1[1]);
}
