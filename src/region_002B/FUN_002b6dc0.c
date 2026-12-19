#include "m2c_prelude.h"
void FUN_0029e450(s32);
s32 FUN_0029e9b0(s32,s32,s32,s32,s32,s32,s32);
extern f32 D_004703BC;
extern void FUN_002b6c30();
extern f32 D_004580B0[];
extern f32 D_004580B4[];
extern f32 D_004580B8[];
extern f32 D_004580BC[];
extern s32 D_004580C0[];
extern s32 D_004580C4[];
extern s32 D_004580C8[];
extern f32 D_00458A50[];
extern f32 D_00458A54[];
extern f32 D_00458A58[];
extern f32 D_00458A5C[];
extern s32 D_00458A60[];
extern s32 D_00458A64[];
extern s32 D_00458A68[];
void FUN_002b6dc0(u8 *arg0)
{
  u8 *p = *((u8 **) (arg0 + 0x30));
  u32 flag = ((*((u16 *) (p + 0xB2))) & 1) != 0;
  f32 t = *((f32 *) (p + 0xC0));
  f32 r;
  s32 idx;
  void (*fn)();
  if (t != 0.0f)
  {
    r = t - (0.125f * D_004703BC);
    *((f32 *) (p + 0xC0)) = r;
    if (r < 0.0f)
    {
      *((f32 *) (p + 0xC0)) = 0.0f;
    }
  }
  if ((*((u16 *) (p + 0xB0))) == 3)
  {
    *((f32 *) (p + 0xBC)) = 0.0f;
  }
  else
  {
    if ((*((u16 *) (p + 0xB0))) == 2)
    {
      t = *((f32 *) (p + 0xBC));
      if (!(t <= 0.0f))
      {
        r = t - (2.0f * D_004703BC);
        *((f32 *) (p + 0xBC)) = r;
        if (r < 0.0f)
        {
          *((f32 *) (p + 0xBC)) = 0.0f;
        }
      }
    }
    else
    {
      if ((*((u16 *) (p + 0xB0))) == 4)
      {
        t = *((f32 *) (p + 0xBC));
        if (t < 20.0f)
        {
          r = t + (2.0f * D_004703BC);
          *((f32 *) (p + 0xBC)) = r;
          if (!(r <= 20.0f))
          {
            *((f32 *) (p + 0xBC)) = 20.0f;
          }
        }
      }
    }
  }
  if (*((s32 *) p))
  {
    FUN_0029e450(*((s32 *) p));
  }
  if (*((s16 *) (p + 0xB4)) >= 0)
  {
    *((s32 *) p) = FUN_0029e9b0(*((s16 *) (p + 0xB4)), 0, *((s16 *) (p + 0xB6)), (flag & 0xFFFF) + 1, 0xEFC, 0xEFE, 0xEFD);
    idx = flag;
    idx = (idx & 0xFFFF) * 28;
    *((f32 *) (p + 0xc4)) = *((f32 *) (idx + (((u8 *) D_004580B0) + ((*((s16 *) (p + 0xB4))) * 56))));
    *((f32 *) (p + 0xc8)) = *((f32 *) (idx + (((u8 *) D_004580B4) + ((*((s16 *) (p + 0xB4))) * 56))));
    *((f32 *) (p + 0xcc)) = *((f32 *) (idx + (((u8 *) D_004580B8) + ((*((s16 *) (p + 0xB4))) * 56))));
    *((f32 *) (p + 0xd0)) = *((f32 *) (idx + (((u8 *) D_004580BC) + ((*((s16 *) (p + 0xB4))) * 56))));
    *((s32 *) (p + 0xd4)) = *((s32 *) (idx + (((u8 *) D_004580C0) + ((*((s16 *) (p + 0xB4))) * 56))));
    *((s32 *) (p + 0xd8)) = *((s32 *) (idx + (((u8 *) D_004580C4) + ((*((s16 *) (p + 0xB4))) * 56))));
    *((s32 *) (p + 0xdc)) = *((s32 *) (idx + (((u8 *) D_004580C8) + ((*((s16 *) (p + 0xB4))) * 56))));
  }
  else
  {
    *((s32 *) p) = FUN_0029e9b0(*((s16 *) (p + 0xB4)), 0, 0, (flag & 0xFFFF) + 1, -1, -1, -1);
    idx = flag;
    idx = (idx & 0xFFFF) * 28;
    *((f32 *) (p + 0xc4)) = *((f32 *) (((u8 *) D_00458A50) + idx));
    *((f32 *) (p + 0xc8)) = *((f32 *) (((u8 *) D_00458A54) + idx));
    *((f32 *) (p + 0xcc)) = *((f32 *) (((u8 *) D_00458A58) + idx));
    *((f32 *) (p + 0xd0)) = *((f32 *) (((u8 *) D_00458A5C) + idx));
    *((s32 *) (p + 0xd4)) = *((s32 *) (((u8 *) D_00458A60) + idx));
    *((s32 *) (p + 0xd8)) = *((s32 *) (((u8 *) D_00458A64) + idx));
    *((s32 *) (p + 0xdc)) = *((s32 *) (((u8 *) D_00458A68) + idx));
  }
  if (FUN_002b6c30 == 0)
  {
    fn = 0;
  }
  else
  {
    fn = FUN_002b6c30;
  }
  *((void (**)()) (arg0 + 0x1C)) = fn;
}

