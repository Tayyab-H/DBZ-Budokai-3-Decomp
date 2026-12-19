#include "m2c_prelude.h"
extern void (*D_00468170[])(void);
extern u8 * D_00470570;
void FUN_001a80e0(void)
{
  s32 i;
  u8 *base;
  u8 *out;
  u8 *entry;
  u8 *src;
  u8 *dst;
  s32 state;
  i = 0;
  base = D_00470570;
  out = base + 0xA0;
  goto test;
  loop:
  {
    entry = (base + ((s32) (i * 0x2020U))) + 0x830;
    if ((*((s8 *) (entry + 0x2005))) == 0)
    {
      src = entry + 0xA0;
      dst = out + ((s32) (i * 16U));
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
      src = entry + 0xB0;
      dst = (out + ((s32) (i * 16U))) + 0x40;
      /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
    }
  }

  i++;
  test:
  if (i < (*((s32 *) (D_00470570 + 0x88D8))))
  {
    goto loop;
  }

  state = *((s32 *) (out + 0x184));
  if ((state >= 0) && (state < 5))
  {
    D_00468170[state]();
  }
  if ((*((s32 *) (base + 0x88EC))) == 0)
  {
    *((f32 *) (out + 0x138)) = (*((f32 *) (out + 0x138))) + ((*((f32 *) (out + 0x130))) * (*((f32 *) (base + 0x88F0))));
  }
}
