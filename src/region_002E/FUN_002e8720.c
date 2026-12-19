#include "m2c_prelude.h"

typedef struct {
    u8 pad0[0x152];
    s16 state;
    u8 pad154[8];
    s32 timer;
    s32 index;
    u8 pad164[0x1C];
} State;

extern State D_00457120;
extern s16 D_005C9D80[];
extern s16 D_004E05E0[];
void *memcpy_00125740(void *, const void *, unsigned int);

void FUN_002e8720(void)
{
  State local = D_00457120;
  s32 timer;
  s32 value;
  register s16 *dst = D_005C9D80;
  s32 *new_var;
  memcpy_00125740((0, dst), &local, 0x180);

  timer = 5;
  dst[0xA9] = timer;
  value = *D_004E05E0;
  if (value > 0)
    timer = value * 60;
  else
    timer = -1;
  *((s32 *) (dst + 0xAE)) = timer;
  *((s32 *) (dst + 0xB0)) = -1;
}

