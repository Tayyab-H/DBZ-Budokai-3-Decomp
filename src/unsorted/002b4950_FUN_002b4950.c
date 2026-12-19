#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002b4950 (.L002B4A18). */

M2C_UNK dispatch_registered_resource_format();
extern u8 *D_00470900;
extern void FUN_002b47d0();

void FUN_002b4950(u8 *arg0)
{
  M2C_UNK *var_v1_2;
  s32 temp_a0_2;
  s32 temp_a1;
  s32 var_v1;
  u8 *temp_a0;
  s8 *new_var;
  u8 *temp_s0;
  if ((*((s32 *) (((s8 *) D_00470900) + 0x2C))) == 1)
  {
    temp_a1 = *((s32 *) (((s8 *) arg0) + 0x30));
    temp_a0 = D_00470900 + (temp_a1 * 0x1C8);
    temp_s0 = temp_a0 + 0x48;
    new_var = (s8 *) temp_s0;
    if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_a0) + 0x48)))) + 4))) == 3)
    {
      dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470900) + 0)))) + 0x54)), temp_a1, D_00470900);
      *((s32 *) (new_var + 8)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_a0) + 0x48)))) + 0x54)));
      temp_a0_2 = *((s32 *) (new_var + 0xC));
      switch (temp_a0_2)
      {
        case 0:
          *((s32 *) (((s8 *) temp_s0) + 0xC)) = 1;
          break;

        case 2:
          *((s32 *) (((s8 *) temp_s0) + 0xC)) = 3;
          break;

      }

      var_v1_2 = &FUN_002b47d0;
      *((M2C_UNK **)((s8 *)arg0 + 0x1C)) = var_v1_2 == 0 ? 0 : var_v1_2;
    }
  }
}


