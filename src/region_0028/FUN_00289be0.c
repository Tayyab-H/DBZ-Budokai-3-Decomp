#include "m2c_prelude.h"
s32 FUN_001a2010();
s32 FUN_001a21d0();
void FUN_002898f0();
void FUN_00289df0();
extern M2C_UNK D_0046B9A0[];
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_00470838;
extern s32 D_0047084C;
extern s32 D_00492E44[];
extern M2C_UNK D_005AA3C0[];

void FUN_00289be0(u8 *arg0)
{
  s32 *temp_a3;
  s32 temp_a2;
  void (*var_v1)();
  void (*var_v1_2)();
  void (*var_v1_3)();
  void (*var_v1_4)();
  switch (D_004704F8) {
    case 2: break;
    case 3: D_004704FC = -5; break;
    default: return;
  }
  temp_a3 = (&D_00470838) + D_0047084C;
  temp_a2 = *temp_a3;
  if (temp_a2 & 0x8000) {
    var_v1 = &FUN_00289df0;
    D_0047084C ^= 1;
    var_v1 = &FUN_00289df0 == 0 ? 0 : &FUN_00289df0;
    *((void (**)()) (arg0 + 0x1C)) = var_v1;
    if ((&D_00470838)[D_0047084C] & 0x8000) {
      D_0047084C ^= 1;
    } else {
    if (FUN_001a2010(D_0047084C, 0, 0) != 0) {
      D_0047084C ^= 1;
    } else {
      var_v1_2 = &FUN_00289be0;
      var_v1_2 = var_v1_2 == 0 ? 0 : var_v1_2;
      *((void (**)()) (arg0 + 0x1C)) = var_v1_2;
    }
    }
    return;
  }
  switch (D_004704FC) {
    case 0:
      if (temp_a2 != 0 && temp_a2 != 1) goto fallback;
    case -1:
      if (D_00492E44[D_0047084C * 16] == 0) {
        *temp_a3 = 5;
        goto fallback;
      }
      if (FUN_001a21d0(D_0047084C, 0, D_0046B9A0, D_005AA3C0, 6) != 0) goto fallback;
      (&D_00470838)[D_0047084C] = 2;
      var_v1_3 = &FUN_002898f0;
      var_v1_3 = &FUN_002898f0 == 0 ? 0 : &FUN_002898f0;
      *((void (**)()) (arg0 + 0x1C)) = var_v1_3;
      return;
    case -2:
      *temp_a3 = 5;
      break;
    case -5:
    default:
      *temp_a3 = 1;
      break;
  }
fallback:
  D_0047084C ^= 1;
  var_v1_4 = &FUN_00289df0;
  var_v1_4 = &FUN_00289df0 == 0 ? 0 : &FUN_00289df0;
  *((void (**)()) (arg0 + 0x1C)) = var_v1_4;
}
