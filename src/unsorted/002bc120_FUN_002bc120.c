#include "m2c_prelude.h"

typedef struct { s32 v[4]; } Block16;
s32 FUN_0022bf80(s32);
void FUN_0028ee90(void *, void *, void *, void *, Block16 *, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_00143d60(s32, s32, s32, s32);
void FUN_002b5fd0(u64, u8);
extern Block16 D_00455DF0;
extern u8 *D_00470910;
extern u16 D_00492FCE[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern void FUN_002bc090();

void FUN_002bc120(u8 *arg0)
{
  Block16 local = D_00455DF0;
  u16 flags;
  void (*callback)();
  if (FUN_0022bf80(*((s32 *) (D_00470910 + 0x1C0))) == 0xFF)
  {
    flags = D_00492FCE[(*D_004B4B63) * 0x5C];
    if (flags & 1)
    {
      FUN_002b5fd0(((u64) 0x100000) << 32, (1 << (*D_004B4B63)) & 0xFF);
      return;
    }
    if (flags & 0x5000)
    {
      FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C, D_00470910 + 0x158, D_00470910 + 0x168, &local, *((s32 *) (D_00470910 + 0x274)), *((s32 *) (D_00470910 + 0x278)), 0x600000);
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 5, 0);
      }
      callback = FUN_002bc090;
      *((void (**)()) (arg0 + 0x1C)) = (callback == 0) ? 0 : callback;
    }
  }
}

