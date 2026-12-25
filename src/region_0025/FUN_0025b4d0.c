#include "m2c_prelude.h"
extern u8 *D_00470000;
typedef struct { f32 x,y,z,w; } Vec;
void FUN_0020d120(u8 *, u8 *, s32, f32);
void FUN_0020d290(u8 *, u8 *, s32, f32);
void FUN_0020d400(void *, const void *, u32);
void *FUN_0020d9f0(s32);
void FUN_0020e620(s32, const f32 *, s32);


void FUN_0025b4d0(u8 *arg0)
{
  u128 sp40;
  u8 *out = FUN_0020d9f0(*((s32 *) arg0));
  u8 *data = *((u8 **) (arg0 + 0x18));
  s16 kind = *((s16 *) (data + 0x54));
  switch (kind)
  {
    case 0:
    {
      u8 *src = D_00470000;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(out)
}
      ((Vec *)out)->w = 1.0f;


      break;
    }

    case 1:
    {
      u8 *src;
      FUN_0020d400(&sp40, *((u8 **) (arg0 + 8)), *((s16 *) (data + 0x5A)));
      src = (u8 *) (&sp40);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(out)
}
      break;
    }

    case 2:
    {
      u8 *src;
      u8 *add;
      FUN_0020d400(&sp40, *((u8 **) (arg0 + 8)), *((s16 *) (data + 0x5A)));
      add = data + 0x10;
      src = (u8 *) (&sp40);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
lqc2 vf2, 0(add)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(out)
}
      break;
    }

    case 3:
      FUN_0020d120(out, *((u8 **) (arg0 + 8)), *((s16 *) (data + 0x5A)), *((f32 *) (data + 0x10)));
      break;

    case 4:
      FUN_0020d290(out, *((u8 **) (arg0 + 8)), *((s16 *) (data + 0x5A)), *((f32 *) (data + 0x18)));
      break;

    case 5:
      FUN_0020d290(out, *((u8 **) (arg0 + 8)), *((s16 *) (data + 0x5A)), *((f32 *) (data + 0x18)));
      break;

    case 6:
    {
      u8 *src;
      FUN_0020d400(&sp40, *((u8 **) ((*((u8 **) (arg0 + 8))) + 0x1354)), *((s16 *) (data + 0x5A)));
      src = (u8 *) (&sp40);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(out)
}
      break;
    }

    case 7:
    {
      u8 *src;
      u8 *add;
      FUN_0020d400(&sp40, *((u8 **) ((*((u8 **) (arg0 + 8))) + 0x1354)), *((s16 *) (data + 0x5A)));
      add = data + 0x10;
      src = (u8 *) (&sp40);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
lqc2 vf2, 0(add)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(out)
}
      break;
    }

    case 8:
      FUN_0020d120(out, *((u8 **) ((*((u8 **) (arg0 + 8))) + 0x1354)), *((s16 *) (data + 0x5A)), *((f32 *) (data + 0x10)));
      break;

    case 9:
      FUN_0020d290(out, *((u8 **) ((*((u8 **) (arg0 + 8))) + 0x1354)), *((s16 *) (data + 0x5A)), *((f32 *) (data + 0x18)));
      break;

    case 10:
      FUN_0020d290(out, *((u8 **) ((*((u8 **) (arg0 + 8))) + 0x1354)), *((s16 *) (data + 0x5A)), *((f32 *) (data + 0x18)));
      break;

  }

  FUN_0020e620(*((s32 *) arg0), (const f32 *)out, 1);
}



