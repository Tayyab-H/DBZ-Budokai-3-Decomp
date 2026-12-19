#include "m2c_prelude.h"

s32 FUN_0021c2a0(s32);
void FUN_0021c660(s32);
void collect_and_render_records_for_node(s32);
extern void *D_00470570;

void FUN_002ccfd0(void *arg0)
{
  s32 *p;
  s32 *q;
  s32 i;
  if (*((s8 *) D_00470570 + 0x8975) == 1 || FUN_0021c2a0(0x80000000) == 0) return;
  if (FUN_0021c2a0(1) == 0) return;
  p = (s32 *)((u8 *)arg0 + 0x30);
  FUN_0021c660(*(s32 *)((u8 *)*(void **)p + 0xC));
  for (i = 0; i < 3; i++) {
    if (p[i + 1] != 0) collect_and_render_records_for_node(p[i + 1]);
  }
  if (p[4] != 0) collect_and_render_records_for_node(p[4]);
  if (p[5] != 0) collect_and_render_records_for_node(p[5]);
}
