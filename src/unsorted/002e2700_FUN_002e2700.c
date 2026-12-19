#include "m2c_prelude.h"
s32 FUN_002b4c80();
M2C_UNK FUN_002b4cc0();
M2C_UNK FUN_002e2290();
extern u8 D_005C4120[];
extern void FUN_002e2850();

void FUN_002e2700(u8 *arg0)
{
  s32 sp50[8];
  void *var_a0;
  u8 *temp_s2;
  u8 *temp_s1;
  u32 temp_v1;
  s32 temp_s0;
  s32 var_s0;
  temp_s2 = *((u8 **) (arg0 + 0x30));
  temp_s1 = *((u8 **) (temp_s2 + 0xC));
  FUN_002e2290(temp_s2);
  switch (*D_005C4120)
  {
    case 0:
      var_s0 = 0;
      break;

    case 1:

    case 2:
      var_s0 = ((*((s8 *) (temp_s2 + 2))) != 0) ? (2) : (1);
      break;

  }

  if (FUN_002b4c80(var_s0) == 9)
  {
    temp_s0 = *((s8 *) ((*((u8 **) (temp_s1 + 0x78))) + 0xB60));
    FUN_002b4cc0(var_s0, sp50);
    temp_v1 = temp_s0 * 0xE;
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x44)) = sp50[1];
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x46)) = sp50[2];
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x48)) = sp50[3];
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x4A)) = sp50[4];
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x4C)) = sp50[5];
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x4E)) = sp50[6];
    *((s16 *) (((u8 *) (temp_v1 + (*((u32 *) (temp_s1 + 0x78))))) + 0x50)) = sp50[7];
    var_a0 = (void *) FUN_002e2850;
    *((void **) (arg0 + 0x1C)) = (var_a0 == 0) ? 0 : var_a0;
  }
}


