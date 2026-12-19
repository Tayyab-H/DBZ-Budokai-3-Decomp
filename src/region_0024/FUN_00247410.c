#include "m2c_prelude.h"

M2C_UNK FUN_0020de30();
M2C_UNK FUN_00244cc0();
M2C_UNK FUN_00248c80();
M2C_UNK FUN_00252b20();
M2C_UNK FUN_0025be40();
M2C_UNK FUN_002ca490();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_record_word_0x38_to_minus_one();
extern void *D_0046FE4C;
extern s32 D_00470570;
extern u8 D_0058CAA0[];

void FUN_00247410(void)
{
  s32 i;
  u8 *q;
  s32 off;
  u8 *p;
  s32 a;
  u8 *r;
  off = 0;
  p = D_0058CAA0;
  for (i = 0; i < 2; i++)
  {
    r = ((u8 *) (D_00470570 + off)) + 0x830;
    q = p + 0x10;
    if ((*((s16 *) (p + 0x3E))) == 0)
    {
      FUN_00244cc0(*((s32 *) (r + 0x1350)), 1);
    }
    a = *((s32 *) (q + 0x30));
    if (a != 0)
    {
      set_record_word_0x38_to_minus_one(a);
      *((s32 *) (q + 0x30)) = 0;
    }
    off += 0x2020;
    p += 0x480;
  }

  retire_tcb_records_by_masks(0x400, 0x800002, 0);
  if ((*((s16 *) (((s8 *) D_0046FE4C) + 0x916))) != 0)
  {
    FUN_0020de30();
    *((s16 *) (((s8 *) D_0046FE4C) + 0x916)) = 0;
  }
  *((s16 *) (((s8 *) D_0046FE4C) + 0x914)) = 0;
  FUN_00248c80();
  FUN_00252b20();
  FUN_0025be40();
  FUN_002ca490();
}

