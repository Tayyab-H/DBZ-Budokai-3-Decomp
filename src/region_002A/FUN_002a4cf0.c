#include "m2c_prelude.h"

extern M2C_UNK D_002A4D60[];
extern u8 *D_004708D0;
extern M2C_UNK D_00492FCE[];
extern s8 D_004B4B63[];

s32 FUN_002a4cf0(u8 *arg0)
{
  M2C_UNK new_var;
  *((M2C_UNK **) (((s32 *) arg0) + 0x4)) = &(*D_002A4D60);
  new_var = (((((*((&(*D_00492FCE)) + ((*D_004B4B63) * 0x2E))) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu;
  if (((*((s32 *) (((s8 *) D_004708D0) + 0x14))) & 0x8000) && (new_var & 8))
  {
    return 1;
  }
  return 3;
}


