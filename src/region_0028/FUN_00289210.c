#include "m2c_prelude.h"

s32 FUN_001a21d0(s32, s32, void *, void *, s32);
void FUN_00288870(s32);
extern u8 D_0046B9A0[];
extern u8 D_005AA3C0[];
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_00470838;
extern s32 D_0047084C;
extern s32 D_00470854;
extern void (*D_00470894)();
extern void FUN_00288bf0();
extern void FUN_00288e70();
extern void FUN_00289380();
extern void FUN_0028ddf0();

void FUN_00289210(u8 *arg0)
{
  void (*var_v1)();
  void (*var_v1_2)();
  void (*var_v1_3)();
  switch (D_004704F8)
  {
    case 2:
      break;

    case 3:
      D_004704FC = -5;
      break;

    default:
      return;

  }

  switch (D_004704FC)
  {
    case 0:
      if ((&D_00470838)[D_0047084C] != 0)
    {
      goto fallback;
    }

    case -1:

    case -2:
      if (FUN_001a21d0(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) != 0)
    {
      goto fallback;
    }
      (&D_00470838)[D_0047084C] = 2;
      var_v1 = &FUN_00288e70;
      var_v1 = &FUN_00288e70 == 0 ? 0 : &FUN_00288e70;
      *((void (**)()) (arg0 + 0x1C)) = var_v1;
      return;

    case -5:

    default:
      (&D_00470838)[D_0047084C] = 1;
      FUN_00288870(5);
      var_v1_2 = &FUN_0028ddf0;
      var_v1_2 = (var_v1_2 == 0) ? (0) : (var_v1_2);
      *((void (**)()) (arg0 + 0x1C)) = var_v1_2;
      D_00470894 = &FUN_00288bf0;
      D_00470854 = 1;
      return;

  }

  fallback:
  var_v1_3 = &FUN_00289380;

  var_v1_3 = (var_v1_3 == 0) ? (0) : (var_v1_3);
  *((void (**)()) (arg0 + 0x1C)) = var_v1_3;
}

