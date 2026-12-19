#include "m2c_prelude.h"

void FUN_0029aac0(s32, s32, s32);
s32 FUN_002a1020(s32);
f32 FUN_002b06a0(void);
void retire_tcb_record(void *);
extern s32 D_004708B4;
extern u8 *D_004708D0;

void FUN_002a7160(void *arg0)
{
  u8 *s0 = D_004708D0;
  f32 f;
  void *p;
  if (s0 == 0)
  {
    if (arg0)
    {
      retire_tcb_record(arg0);
    }
    return;
  }
  if (FUN_002a1020(2) != 0)
    return;
  f = *(f32 *)(s0 + 0x12C) + FUN_002b06a0();
  *(f32 *)(s0 + 0x12C) = f;
  if (f < 10.0f)
    return;
  if (D_004708B4 != 0)
  {
    FUN_0029aac0(0x3000, 0x4000, *(s32 *)(s0 + 0x124));
  }
  else if (arg0)
  {
    retire_tcb_record(arg0);
  }
  p = *(void **)(s0 + 0x128);
  if (p)
  {
    retire_tcb_record(p);
    *(s32 *)(s0 + 0x128) = 0;
  }
}
