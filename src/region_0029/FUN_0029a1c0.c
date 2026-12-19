#include "m2c_prelude.h"

M2C_UNK FUN_00299390();
extern u8 *D_004708B4;

void FUN_0029a1c0(void)
{
  s8 temp_a1;
  u8 *temp_v1;
  temp_a1 = *((s8 *) (((s8 *) D_004708B4) + 0x1BD));
  switch (temp_a1)
  {
    case 0:
      temp_v1 = *((u8 **) (((s8 *) D_004708B4) + 0xC));
      if ((temp_v1 == ((void *) 0)) || ((*((s16 *) (((s8 *) temp_v1) + 4))) == 3))
    {
      FUN_00299390();
      *((s8 *) (((s8 *) D_004708B4) + 0x1BD)) = 2;
      return;
    }

    break;
    case 1:
      return;
    case 2:
      break;
    case 3:
      return;

  }

}
