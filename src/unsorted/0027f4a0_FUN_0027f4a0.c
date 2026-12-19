#include "m2c_prelude.h"
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_00269980(void);
s8 FUN_0027daa0(void *);
s8 FUN_0027dab0(void *);
void FUN_0027dac0(void *, s8);
void FUN_0027db20(void *);
void FUN_0027e9c0(void *);
void FUN_002b9850(void);
extern u8 D_00492FC0[];
extern f32 D_004E0614[];
struct Obj_0027F8B0_a0;
extern void FUN_0027f8b0(struct Obj_0027F8B0_a0 *);
typedef void (*Transition)(struct Obj_0027F8B0_a0 *);
typedef struct { u8 *actor[2]; u8 retained[0x38]; f32 scale; } TransitionOwners;
void FUN_0027f4a0(u8 *arg0)
{
  u8 **p = (*(TransitionOwners **)(arg0 + 0x38))->actor;
  u8 *state;
  unsigned char active;
  s32 i;
  u8 *flags = D_00492FC0;
  u8 **q = p;
  u8 *new_var2;
  TransitionOwners *r;
  Transition callback;
  active = 0;
  i = 0;
  do
  {
    if ((*((u16 *) (flags + 0xE))) & 0x1000)
    {
      state = *((u8 **) ((*q) + 0x30));
      switch ((s8) FUN_0027dab0(*q))
      {
        case 4:
          active = (s64) 1;
          break;

        case 5:
          if (((s8) FUN_0027daa0(*q)) == 1)
        {
          state[6] &= 0xF7;
          FUN_0027dac0(*q, 4);
        }
          break;

      }

    }
    i++;
    flags += 0xB8;
    q++;
  }
  while (i < 2);
  if (active)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    i = 0;
    do
    {
      FUN_0027db20(*p);
      i++;
      p++;
    }
    while (i < 2);
    r = *(TransitionOwners **)(arg0 + 0x38);
    new_var2 = arg0 + 0x30;
    state = new_var2;
    FUN_0027e9c0(r);
    r->scale = 60.0f;
    switch (*((s8 *) (state + 4)))
    {
      case 0:
        FUN_00269980();
        break;

      case 1:
        FUN_002b9850();
        break;

    }

    callback = FUN_0027f8b0;
    *(Transition *)(arg0 + 0x1C) = callback == 0 ? (Transition)0 : callback;
    return;
  }
  return;

}
