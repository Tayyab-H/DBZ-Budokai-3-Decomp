#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_00269980(void);
s64 FUN_0027daa0(void *);
s64 FUN_0027dab0(void *);
void FUN_0027dac0(void *,s32);
void FUN_0027db20(void *);
void FUN_0027e9c0(void *);
void FUN_002b9850(void);
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];
extern void FUN_0027f8b0(void);
static inline void reset(u8 **r, volatile u8 *sub) {
 FUN_0027e9c0(r);
 *(f32 *)((u8 *)r+0x40)=60.0f;
 switch (*(s8 *)(sub+4)) {
 case 0: FUN_00269980(); break;
 case 1: FUN_002b9850(); break;
 }
}
void FUN_0027f070(u8 *arg0)
{
  s32 i;
  u8 **p = *((u8 ***) (arg0 + 0x38));
  u8 *new_var;
  int new_var2;
  u8 **q;
  u8 **r;
  u8 *state;
  u8 *sub;
  u16 flags;
  u8 bits;
  void (*callback)(void);
  s32 result;
  flags = D_00492FCE[0] | D_00493086[0];
  if (((s8) FUN_0027dab0(p[0])) == 4 && ((flags & 0xFFFF) & 0x1000))
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    i = 0;
    q = p;
    do
    {
      FUN_0027db20(*q);
      i++;
      q++;
    }
    while (i < 2);
    new_var = arg0 + 0x30;
    r = *((u8 ***) (arg0 + 0x38));
    sub = new_var;
    reset(r, sub);
    callback = FUN_0027f8b0;
    if (callback == 0)
    {
      callback = (void (*)(void)) 0;
    }
    else
    {
      callback = FUN_0027f8b0;
    }
    *((void (**)(void)) (arg0 + 0x1C)) = callback;
  }
  if (((s8) FUN_0027daa0(p[0])) == 1)
  {
    state = *((u8 **) (p[1] + 0x30));
    bits = state[6];
    if (bits & 8)
    {
      state[6] = bits & 0xF7;
      FUN_0027dac0(p[1], 4);
    }
    if ((((s8) FUN_0027dab0(p[1])) == 4) && ((flags & 0xFFFF) & 0x1000))
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 5, 0);
      }
      state[6] |= 8;
      FUN_0027dac0(p[0], 4);
    }
  }
}
