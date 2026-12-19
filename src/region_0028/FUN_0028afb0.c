#include "m2c_prelude.h"
M2C_UNK FUN_00143d60();
M2C_UNK FUN_00143f20(s32, s32, f32);
s32 FUN_001a2010();
M2C_UNK FUN_002880b0();
M2C_UNK FUN_00288870();
extern M2C_UNK D_0028DDF0[];
extern s32 D_0047084C, D_00470854, D_00470858, D_00470864, D_00470868;
extern M2C_UNK *D_00470894;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[], D_00493086[], D_0049308A[], D_004930EA[];
extern f32 D_004E0614[];
extern void FUN_0028a730();
extern void FUN_0028c580();
extern void FUN_0028d4d0();
void FUN_0028afb0(u8 *arg0)
{
 M2C_UNK *p;
 M2C_UNK *p2;
 M2C_UNK *p3;
 M2C_UNK *p4;
 s32 buttons;
 s32 nav;
 FUN_002880b0(D_00470854);
 buttons = *D_00492FCE | *D_00493086;
 if (buttons & 0x1000) {
  FUN_00143f20(0, 0, *D_004E0614);
  if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0, 0, 5, 0);
  FUN_00288870(2);
  if (D_0028DDF0 == 0) p = 0;
  else p = D_0028DDF0;
  *(M2C_UNK **)(arg0 + 0x1C) = p;
  D_00470894 = FUN_0028a730;
  D_00470854 = 1;
 } else if (buttons & 0x4000) {
  if (D_00470854 != 0) {
   FUN_00143f20(0, 0, *D_004E0614);
   if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0, 0, 5, 0);
   FUN_00288870(2);
   if (D_0028DDF0 == 0) p2 = 0;
   else p2 = D_0028DDF0;
   *(M2C_UNK **)(arg0 + 0x1C) = p2;
   D_00470894 = FUN_0028a730;
   D_00470854 = 1;
  } else {
   FUN_00143f20(0, 0, *D_004E0614);
   if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0, 0, 3, 0);
   if (FUN_001a2010(D_0047084C, 0, 1)) {
    FUN_00288870(4);
    if (D_0028DDF0 == 0) p3 = 0;
    else p3 = D_0028DDF0;
    *(M2C_UNK **)(arg0 + 0x1C) = p3;
    D_00470858 = 3;
    D_00470894 = FUN_0028c580;
    D_00470854 = 1;
   } else {
    D_00470864 = 0;
    D_00470868 = 0;
    FUN_00288870(0x20);
    if (FUN_0028d4d0 == 0) p4 = 0;
    else p4 = FUN_0028d4d0;
    *(M2C_UNK **)(arg0 + 0x1C) = p4;
   }
  }
  return;
 } else {
  nav = ((*D_00492FD2 | *D_00493032) | (*D_0049308A | *D_004930EA)) & 0x50;
  switch (nav) {
   case 0x10:
   case 0x40:
    FUN_00143f20(0, 0, *D_004E0614);
    if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0, 0, 2, 0);
    D_00470854 ^= 1;
    break;
   default: return;
  }
 }
}
