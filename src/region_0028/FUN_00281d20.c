#include "m2c_prelude.h"

M2C_UNK FUN_002811d0();
s32 FUN_002b4c80();
M2C_UNK FUN_002b4cc0();
M2C_UNK FUN_002f92c0();
extern void FUN_00281e40();

#define B (*(s32 *)(temp_s1 + 0x78))
void FUN_00281d20(void *arg0)
{
  s32 sp50[8];
  void *var_a0;
  s32 temp_s0;
  u32 temp_v1;
  u8 *temp_s2;
  u8 *temp_s1;
  temp_s2 = *(u8 **)((u8 *)arg0 + 0x30);
  temp_s1 = *(u8 **)(temp_s2 + 0x10);
  FUN_002811d0(temp_s2);
  temp_s0 = *(s8 *)(temp_s2 + 4) != 0 ? 2 : 1;
  if (FUN_002b4c80(temp_s0) == 9)
  {
    FUN_002b4cc0(temp_s0, sp50);
    FUN_002f92c0(*(s32 *)(temp_s1 + 0x28));
    temp_v1 = *(s8 *)(temp_s1 + 4) * 0xE;
    *(s16 *)((u8 *)(temp_v1 + B) + 0x44) = sp50[1];
    *(s16 *)((u8 *)(temp_v1 + B) + 0x46) = sp50[2];
    *(s16 *)((u8 *)(temp_v1 + B) + 0x48) = sp50[3];
    *(s16 *)((u8 *)(temp_v1 + B) + 0x4A) = sp50[4];
    *(s16 *)((u8 *)(temp_v1 + B) + 0x4C) = sp50[5];
    *(s16 *)((u8 *)(temp_v1 + B) + 0x4E) = sp50[6];
    *(s16 *)((u8 *)(temp_v1 + B) + 0x50) = sp50[7];
    temp_s2[2] = 2;
    var_a0 = (void *)FUN_00281e40;
    if (FUN_00281e40 == 0)
    {
      var_a0 = 0;
    }
    *(void **)((u8 *)arg0 + 0x1C) = var_a0;
  }
}
