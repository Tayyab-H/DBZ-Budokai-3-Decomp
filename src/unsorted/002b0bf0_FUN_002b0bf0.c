#include "m2c_prelude.h"

extern s8 D_004B4B41[];
extern s8 D_004B4B57[];
extern M2C_UNK D_004E0660[];

s32 FUN_002b0bf0(s32 arg0)
{
  int new_var3;
  u8 *temp_a0;
  int new_var;
  char new_var5;
  u8 **new_var4;
  int new_var2;
  temp_a0 = (&(*D_004E0660)) + (arg0 * 0xA);
  switch (*D_004B4B41)
  {
    case 1:
      if (!(temp_a0[0xB] & 0x40))
        return 0;
      goto block_10;

    default:

    case 0:

    case 4:

    case 5:
      goto block_10;

    case 6:
      goto block_10;

    case 2:
      if (!((*((u8 *) (((s8 *) temp_a0) + 0xB))) & 0x80))
    {
      return 0;
    }
      goto block_10;

    case 3:
      if ((!((*((u8 *) (((s8 *) temp_a0) + 0xB))) & 0x10)) && ((*D_004B4B57) != 3))
    {
      return 0;
    }
      block_10:
    return 1;


  }

}





