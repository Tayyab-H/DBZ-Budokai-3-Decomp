#include "m2c_prelude.h"

typedef struct { u8 pad[0x13A4]; s16 h; u8 pad2[0x1AC4 - 0x13A6]; s32 w; u8 pad3[0x2020 - 0x1AC8]; } Ent;
void update_character_completion_state(Ent *p);
extern u8 *D_00470570;

s32 FUN_001aca80(void)
{
  s32 i;
  u8 *base;
  Ent *arr;

  base = D_00470570;
  arr = (Ent *)(base + 0x830);
  for (i = 0; i < *(s32 *)(base + 0x88D8); i++)
  {
    update_character_completion_state(&arr[i]);
  }
  if (*(s8 *)(base + 0x8AB1) > 0)
  {
    *(s32 *)(base + 0x88FC) = 4;
    *(s32 *)(base + 0x8900) = *(s8 *)(base + 0x8AB1) - 1;
    *(s32 *)(base + 0x8904) = arr[*(s32 *)(base + 0x8900)].h;
    arr[1 - *(s32 *)(base + 0x8900)].w = 0;
    *(s8 *)(base + 0x8AB1) = -*(s8 *)(base + 0x8AB1);
    return 1;
  }
  return 0;
}
