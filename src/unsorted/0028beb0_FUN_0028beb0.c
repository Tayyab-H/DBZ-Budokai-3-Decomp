#include "m2c_prelude.h"
s32 FUN_001ef510(void *,u32);
void FUN_001ef730(u8 *);
void FUN_001ef930(u8 *,u8 *);
void FUN_00288870(s32);
s32 memcmp_001256a8(const void *,const void *,u32);
extern void FUN_0028aaa0(), FUN_0028bdb0(), FUN_0028c4c0();
extern void FUN_0028dda0(), FUN_0028ddb0(), FUN_0028ddf0(), FUN_0028df10();
extern s32 D_00470048, D_004704F8, D_00470830, D_0047084C, D_00470850, D_00470858, D_00470898;
extern u8 *D_00470870, *D_00470874;
extern void (*D_00470894)();
extern s8 D_004B4B64[], D_004B4B65[];
extern u8 D_004B4B40[], D_004B4BC0[0x24];

void FUN_0028beb0(u8 *arg0)
{
  void (*var_v1)();
  void (*var_v1_2)();
  void (*var_v1_3)();
  void (*var_v1_4)();
  void (*var_v1_5)();
  void (*var_v1_6)();
  switch (D_004704F8)
  {
    case 2:
      break;

    case 3:
      var_v1 = &FUN_0028bdb0;
      var_v1 = (var_v1 == 0) ? (0) : (var_v1);
      *((void (**)()) (arg0 + 0x1C)) = var_v1;
      D_00470898 = 0;
      return;

    default:
      return;

  }

  if ((D_00470874 != 0) && (memcmp_001256a8(D_004B4BC0, D_00470874, 0x24) == 0))
  {
    FUN_001ef510(D_00470870, 0xD680);
    FUN_001ef930(D_004B4B40, D_00470870);
    FUN_001ef730(D_00470870);
  }
  *D_004B4B65 = 0;
  *D_004B4B64 = D_0047084C;
  switch (D_00470048)
  {
    case 0:
      FUN_001ef510(D_00470870, 0xD680);
      FUN_001ef930(D_004B4B40, D_00470870);
      FUN_001ef730(D_00470870);
      FUN_00288870(0x12);
      var_v1_2 = &FUN_0028ddf0;
      var_v1_2 = (var_v1_2 == 0) ? (0) : (var_v1_2);
      *((void (**)()) (arg0 + 0x1C)) = var_v1_2;
      D_00470850 = 0x78;
      D_00470894 = &FUN_0028aaa0;
      return;

    case 4:

    case 5:

    case 2:
      D_00470858 = 1;
      FUN_00288870(0x1B);
      var_v1_3 = &FUN_0028ddf0;
      var_v1_3 = (var_v1_3 == 0) ? (0) : (var_v1_3);
      *((void (**)()) (arg0 + 0x1C)) = var_v1_3;
      D_00470858 = 1;
      D_00470850 = 0x78;
      D_00470894 = &FUN_0028c4c0;
      return;

    case 8:

    case 9:
      D_00470830 = 1;
      var_v1_4 = &FUN_0028df10;
      var_v1_4 = (var_v1_4 == 0) ? (0) : (var_v1_4);
      *((void (**)()) (arg0 + 0x1C)) = var_v1_4;
      return;

    case 10:
      {
        s32 reason = 1;
        FUN_00288870(-1);
        D_00470894 = &FUN_0028dda0;
        D_00470858 = reason;
        var_v1_5 = (FUN_0028ddb0 == 0) ? (0) : (FUN_0028ddb0);
        *((void (**)()) (arg0 + 0x1C)) = var_v1_5;
        return;
      }

    default:
      D_00470830 = 1;
      var_v1_6 = &FUN_0028df10;
      var_v1_6 = (var_v1_6 == 0) ? (0) : (var_v1_6);
      *((void (**)()) (arg0 + 0x1C)) = var_v1_6;

  }

}
