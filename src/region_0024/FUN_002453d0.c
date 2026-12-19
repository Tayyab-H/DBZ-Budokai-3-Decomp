#include "m2c_prelude.h"

M2C_UNK FUN_00215500();
M2C_UNK FUN_00244280();
extern void *D_0046FDCC;
extern void *D_0046FE4C;
extern void *D_00470570;

void FUN_002453d0(void)
{
  unsigned int var_v0;
  if ((*((s8 *) (((s8 *) D_00470570) + 0x8975))) != 1)
  {
    if ((*((s32 *) (((s8 *) D_0046FDCC) + 0x7C))) != 0)
    {
      FUN_00215500(2);
    }
    if ((*((s32 *) (((s8 *) D_0046FDCC) + 0x98))) != 0)
    {
      FUN_00215500(0x400);
    }
    if ((*((s32 *) (((s8 *) D_0046FDCC) + 0x9C))) != 0)
    {
      if (D_00470570 != ((void *) 0))
      {
        var_v0 = *((s16 *) (((s8 *) D_00470570) + 0x8944));
      }
      else
      {
        var_v0 = 0;
      }
      if (var_v0 != 0)
      {
        if ((*((s16 *) (((s8 *) D_0046FE4C) + 0x91A))) != 0)
        {
          FUN_00215500(0x800);
        }
      }
      else
      {
        *((s16 *) (((s8 *) D_0046FE4C) + 0x91A)) = 0;
        FUN_00215500(0x800);
      }
    }
    FUN_00244280();
  }
}

