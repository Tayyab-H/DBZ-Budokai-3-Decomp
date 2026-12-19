#include "m2c_prelude.h"
s32 FUN_001a2150(s32, s32, void *, void *, s32);
s32 FUN_001a25a0(s32, s32, void *, void *, s32);
M2C_UNK FUN_001ef510();
M2C_UNK FUN_001ef730();
M2C_UNK FUN_0026d9c0();
s32 FUN_00288af0();
extern M2C_UNK D_004536C0[], D_0046B8F0[], D_0046B9E0[], D_005AA3C0[];
extern s32 D_004704F8, D_004704FC, D_0047084C, D_00470860, D_00470898;
extern u8 *D_00470870;
extern void FUN_0028ad20();
extern void FUN_0028bdb0();
extern void FUN_0028beb0();

void FUN_0028ae60(u8 *arg0)
{
  M2C_UNK *callback;
  M2C_UNK *callback2;
  M2C_UNK *callback3;
  switch (D_004704F8)
  {
    case 2:

    case 3:
      break;

    default:
      return;

  }

  {
    if (FUN_00288af0(D_005AA3C0, D_004704FC, D_004536C0))
    {
      D_00470860 |= 4;
      FUN_001ef510(D_00470870, 0xD680);
      *((s8 *) (D_00470870 + 0xD52E)) = 1;
      FUN_0026d9c0(D_00470870, 0x111);
      FUN_001ef730(D_00470870);
    }
    if (FUN_001a2150(D_0047084C, 0, D_0046B9E0, D_005AA3C0, 6))
    {
      if (FUN_001a25a0(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680))
      {
        callback = &FUN_0028bdb0;
        if (callback == 0)
        {
          callback = 0;
        }
        *((void **) (arg0 + 0x1C)) = callback;
        D_00470898 = 0;
      }
      else
      {
        callback2 = &FUN_0028beb0;
        callback2 = callback2 == 0 ? 0 : callback2;
        *((void **) (arg0 + 0x1C)) = callback2;
      }
    }
    else
    {
      callback3 = &FUN_0028ad20;
      callback3 = callback3 == 0 ? 0 : callback3;
      *((void **) (arg0 + 0x1C)) = callback3;
    }
  }
}


