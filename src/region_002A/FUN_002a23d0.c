#include "m2c_prelude.h"

M2C_UNK FUN_002987e0();
M2C_UNK set_global_flag_004705F8();
extern M2C_UNK D_004E77C4[];
extern s8 D_00511450[];

s32 FUN_002a23d0(void)
{
  if (!(!(!(!((((char) (*((&(*D_004E77C4)) + ((*D_00511450) * 0x484)))) & 0x7F) == 0x7F))))) {
    FUN_002987e0(1, 0);
  } else {
    FUN_002987e0(2, 0);
  }
  set_global_flag_004705F8();
  *((s8 *)((&(*D_004E77C4)) + ((*D_00511450) * 0x484))) = 0;
  return 1;
}

