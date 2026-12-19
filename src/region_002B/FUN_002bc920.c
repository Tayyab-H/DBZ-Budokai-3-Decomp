#include "m2c_prelude.h"

typedef struct { u128 data; } Block16;
extern Block16 D_00455DD0;
extern u8 *D_00470910;
extern u8 D_00492FCE[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
void FUN_00143f20(s32, s32, f32);
void FUN_00143d60(s32, s32, s32, s32);
void FUN_002b5fd0(u64, s32);
void FUN_0028ee90(void *, void *, void *, void *, void *, s32, s32, s32);
extern void FUN_002bc7e0();

void FUN_002bc920(u8 *arg0)
{
  Block16 sp20;
  void *var_v1;
  u16 temp_a0;
  sp20 = D_00455DD0;
  temp_a0 = *((u16 *) (D_00492FCE + ((*D_004B4B63) * 0xB8)));
  if (temp_a0 & 1)
  {
    FUN_002b5fd0(0x0020000000000000ULL, (1 << (*D_004B4B63)) & 0xFF);
    return;
  }
  if (temp_a0 & 0x5000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C, D_00470910 + 0x158, D_00470910 + 0x168, &sp20, *((s32 *) (D_00470910 + 0x274)), *((s32 *) (D_00470910 + 0x278)), 0x600000);
    var_v1 = (void *) FUN_002bc7e0;
    if (var_v1 == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = (void *) FUN_002bc7e0;
    }
    *((void **) (arg0 + 0x1C)) = var_v1;
  }
}

