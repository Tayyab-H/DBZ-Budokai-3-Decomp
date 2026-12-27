#include "m2c_prelude.h"
typedef struct { s128 value; } Quad;
void flush_render_packet_batch(void);
extern f32 D_003F01E0[], D_003F01E4[], D_003F01E8[], D_003F01EC[];
extern s32 D_0046FD18;
extern u8 *D_00470228, *D_00470278, *D_0047027C, *D_00470280, *D_0047028C;
extern s32 D_00470270,D_00470274,D_00470288,D_00470290,D_00470294,D_00470298,D_0047029C;
extern s64 D_0047CA10[],D_0047CA18[],D_0047CA28[];
extern s8 D_0047CA20[],D_0047CA21[],D_0047CA22[],D_0047CA23[];
extern s32 D_0047CA24[];
extern f32 D_0047CA30[],D_0047CA34[],D_0047CA38[],D_0047CA3C[];
void FUN_001363d0(s32 arg0, s32 arg1, u8 *arg2, s64 arg3)
{
  u8 *p;
  s32 mode;
  s32 initial;
  s64 bits;
  f32 scale;
  if (!arg2)
  {
    initial = arg1 & 0x700;
    if ((initial != 0x400) && (initial != 0x200))
    {
      switch (initial)
      {
        case 0x300:
          arg1 &= ~0x700;
          arg1 |= 0x200;
          break;

        default:
          arg1 &= ~0x700;
          arg1 |= 0x400;
          break;

      }

    }
  }
  D_00470274 = arg1;
  flush_render_packet_batch();
  p = D_00470228;
  D_00470278 = p;
  D_00470280 = p;
  D_0047027C = p + 0x10;
  if (D_00470288)
  {
    *((s32 *) (p + 0)) = 0x10000007;
    if (!D_0047028C)
    {
      D_0047028C = D_00470278;
    }
  }
  else
  {
    *((s32 *) (p + 0)) = 0x60000007;
  }
  *((s32 *) (p + 4)) = 0;
  *((s32 *) (p + 8)) = 0x11000000;
  *((s32 *) (p + 12)) = 0x13000000;
  *((s32 *) (p + 16)) = 0;
  *((s32 *) (p + 20)) = 0;
  *((s32 *) (p + 24)) = 0;
  *((s32 *) (p + 28)) = 0x50000006;
  *((s64 *) (p + 32)) = 0x1000000000008005LL;
  *((s64 *) (p + 40)) = 14;
  *((s64 *) (p + 48)) = 1;
  *((s64 *) (p + 56)) = 0x46;
  if (arg1 & 0x1000)
  {
    *((s32 *) (p + 64)) = D_0046FD18 | 1;
  }
  else
  {
    *((s32 *) (p + 64)) = D_0046FD18;
  }
  *((s64 *) (p + 72)) = 0x47;
  *((s64 *) (p + 80)) = arg3;
  *((s64 *) (p + 88)) = 0x42;
  p = (u8 *) (((s128 *) p) + 6);
  if (arg0)
  {
    bits = 2;
  }
  else
  {
    bits = 1;
  }
  if (arg1 & 0x20)
  {
    bits |= 0x10;
  }
  if (arg1 & 0x10)
  {
    bits |= 8;
  }
  if (arg1 & 0x800)
  {
    bits |= 0x40;
  }
  if (arg1 & 0x8000)
  {
    bits |= 0x20;
  }
  *D_0047CA10 = bits;
  *D_0047CA18 = 0;
  *((s128 *) p) = *((s128 *) D_0047CA10);
  scale = 255.0f;
  if (((u32) arg1) & 0x20U)
  {
    scale = 128.0f;
  }
  mode = arg1 & 0x700;
  switch (mode)
  {
    case 0x300:
    {
      u8 *dst = (u8 *) D_0047CA30;
      u8 *src = (u8 *) D_003F01E0;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg2)
lqc2 vf2, 0(src)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
      *D_0047CA30 *= scale;
      *D_0047CA34 *= scale;
      *D_0047CA38 *= scale;
      *D_0047CA3C *= 128.0f;
      break;
    }

    case 0x200:
      *D_0047CA30 = (*D_003F01E0) * scale;
      *D_0047CA34 = (*D_003F01E4) * scale;
      *D_0047CA38 = (*D_003F01E8) * scale;
      *D_0047CA3C = 128.0f * (*D_003F01EC);
      break;

    case 0:

    case 0x400:
      *D_0047CA30 = scale;
      *D_0047CA34 = scale;
      *D_0047CA38 = scale;
      *D_0047CA3C = 128.0f;
      break;

    default:
      *D_0047CA30 = (*((f32 *) (arg2 + 0))) * scale;
      *D_0047CA34 = (*((f32 *) (arg2 + 4))) * scale;
      *D_0047CA38 = (*((f32 *) (arg2 + 8))) * scale;
      *D_0047CA3C = 128.0f * (*((f32 *) (arg2 + 12)));
      break;

  }

  {
    u8 *src = (u8 *) D_0047CA30;
    /* VU0 macro code */
asm volatile {
lqc2 vf22, 0(src)
}
  }
  *D_0047CA20 = (s8) (*D_0047CA30);
  *D_0047CA21 = (s8) (*D_0047CA34);
  *D_0047CA22 = (s8) (*D_0047CA38);
  *D_0047CA23 = (s8) (*D_0047CA3C);
  *D_0047CA24 = 1;
  *D_0047CA28 = 1;
  *((Quad *) (p + 16)) = *((Quad *) D_0047CA20);
  p = (u8 *) (((s128 *) p) + 2);
  D_00470270 = 2;
  D_00470290 = 7;
  D_00470294 = 6;
  D_00470298 = 5;
  D_0047029C = arg0;
  D_00470228 = p;
}

