#include "m2c_prelude.h"

void FUN_0028ebf0(s32, s32, s32);
void FUN_0028ec80(void *, void *, void *, void *, void *, s32, s32, s32);
typedef struct { u64 lo; u64 hi; } s128_t;
extern s128_t D_00453EA0;
extern u8 *D_004708B4;

void FUN_0029a9f0(void)
{
  s128_t sp30;
  s32 temp_a0;
  s32 var_s1;
  s32 var_s0;
  sp30 = D_00453EA0;
  if (*(s8 *)(D_004708B4 + 0x1BD) != 0)
  {
    FUN_0028ec80(D_004708B4 + 0x20, D_004708B4 + 0x58, D_004708B4 + 0x60, D_004708B4 + 0x68, &sp30,
                 *(s32 *)(D_004708B4 + 0x1C0), *(s32 *)(D_004708B4 + 0x1C4), 0x500000);
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_a0 = *(s32 *)(D_004708B4 + var_s0 + 0x38);
      if (temp_a0 != 0)
      {
        FUN_0028ebf0(temp_a0, 1, *(s32 *)(*(u8 **)(D_004708B4 + 0x6C) + 0x30) + 0x20);
      }
      var_s1 += 1;
      var_s0 += 4;
    }
    while (var_s1 < 7);
    *(s8 *)(D_004708B4 + 0x1BD) = 2;
  }
  else
  {
    *(s8 *)(D_004708B4 + 0x1BD) = 3;
  }
  *(s8 *)(D_004708B4 + 0x1BE) = 1;
}
