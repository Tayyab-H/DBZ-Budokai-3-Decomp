#include "m2c_prelude.h"

typedef struct {
  u8 *p;
  u32 n;
} Arg;

void FUN_002463b0(s32, Arg *);
void FUN_00246680(s32, Arg *);
void FUN_002528e0(s32, s32);
extern u8 *D_0046FE4C;
extern u8 *D_0046FE54;

void FUN_002470b0(s32 arg0, Arg arg1)
{
  u8 *p = arg1.p;
  u8 *s0 = D_0046FE4C + (*(s32 *) (p + 0x1350)) * 0x480 + 0x10;

  switch (arg1.n)
  {
    case 0:
      if (!(*(s16 *) (D_0046FE54 + 0x60) & 0x100))
      {
        FUN_002528e0(0, 2);
      }
      FUN_00246680(arg0, &arg1);
      break;
    case 1:
      FUN_002528e0(0, -1);
      FUN_002463b0(arg0, &arg1);
      break;
    case 2:
      FUN_002528e0(0, -1);
      FUN_002528e0(0x100, 1);
      break;
    case 3:
      FUN_002528e0(0x80, 1);
      break;
    case 4:
      FUN_002528e0(0x10, 1);
      FUN_002528e0(0x100, 0);
      break;
    case 5:
      if (*(s32 *) (p + 0xB9C) == 0x29)
      {
        (*(s16 *) (s0 + 0x2C))++;
        if (*(s16 *) (s0 + 0x2C) > 3)
        {
          *(s16 *) (s0 + 0x2C) = 3;
        }
      }
      break;
    case 6:
      if (*(s32 *) (p + 0xB9C) == 0x29)
      {
        if (*(s16 *) (s0 + 0x2C) > 0)
        {
          FUN_002528e0(0, 2);
          FUN_00246680(1, &arg1);
          (*(s16 *) (s0 + 0x2C))--;
        }
        *(s16 *) (D_0046FE4C + 0x91A) = 0;
      }
      break;
    case 7:
      if (*(s32 *) (p + 0xB9C) == 0x29)
      {
        *(s16 *) (s0 + 0x2C) = 0;
        *(s16 *) (D_0046FE4C + 0x91A) = 0;
      }
      break;
  }
}
