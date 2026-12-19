#include "m2c_prelude.h"

M2C_UNK FUN_00208e50();
extern u8 D_00216030[];
extern void *D_00470570;

void FUN_00216ef0(void)
{
  s32 var_v1;
  if (D_00470570 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && D_00216030)
  {
    FUN_00208e50(0x04000002, 1);
  }
}

