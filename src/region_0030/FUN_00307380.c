#include "m2c_prelude.h"

void FUN_001f0820();
void FUN_001f0830(s32, s16);
void FUN_002bd400(void *);
void FUN_002bd510();
void FUN_002bfd90();
s64 FUN_00307270(void *);
extern u8 *D_00470910;

void FUN_00307380(void *arg0)
{
  u8 buf[0x40];

  switch (*(s32 *)(D_00470910 + 0x27C))
  {
    case 0:
    case 1:
    case 2:
      break;
    case 3:
      FUN_002bd400(buf);
      FUN_001f0830(0x1B, (s16)FUN_00307270(buf));
      FUN_002bd510();
      FUN_002bfd90();
      FUN_001f0820();
      *(s32 *)((u8 *)arg0 + 0x1C) = 0;
      break;
  }
}
