#include "m2c_prelude.h"

s32 FUN_002cc4a0();
M2C_UNK update_character_completion_state();
extern u8 *D_00470570;

typedef struct { u8 pad[0x13A4]; s16 v; u8 pad2[0x2020 - 0x13A6]; } Chr;

s32 FUN_001ac990(void)
{
  u8 *base = D_00470570;
  Chr *chars = (Chr *)(base + 0x830);
  s32 i = 0;
  if (0 < *(s32 *)(base + 0x88D8))
  {
    Chr *p = chars;
    do
    {
      update_character_completion_state(p);
      i++;
      p++;
    }
    while (i < *(s32 *)(base + 0x88D8));
  }
  if (FUN_002cc4a0() == 4)
  {
    *(s32 *)(base + 0x88FC) = 5;
    *(s32 *)(base + 0x8900) = 0;
    *(s32 *)(base + 0x8904) = (chars + *(s32 *)(base + 0x8900))->v;
    return 1;
  }
  return 0;
}
