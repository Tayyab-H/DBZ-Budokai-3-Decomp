#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00283f30 (.L00284020). */

M2C_UNK dispatch_registered_resource_format();
extern u8 *D_00470824;
extern void FUN_00283ed0();

void FUN_00283f30(u8 *arg0)
{
  M2C_UNK *var_v1_2;
  s32 temp_a0;
  s32 var_a2;
  s32 var_v1;
  u8 *var_a1;
  var_a2 = 0;
  var_a1 = D_00470824;
  loop_1:
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) var_a1) + 0x20)))) + 4))) == 3)
  {
    var_a2 += 1;
    var_a1 += 4;
    if (var_a2 >= 2)
    {
      temp_a0 = 0;
      var_a2 = 0;
      do
      {
        dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (D_00470824 + var_a2)) + 0x20)))) + 0x54)));
        temp_a0 += 1;
        var_a2 += 4;
      }
      while (temp_a0 < 2);
      *((s32 *) (((s8 *) D_00470824) + 0x30)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470824) + 0x20)))) + 0x54)));
      *((s32 *) (((s8 *) D_00470824) + 0x34)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470824) + 0x24)))) + 0x54)));
      temp_a0 = *((s32 *) (((s8 *) D_00470824) + 4));
      switch (temp_a0)
      {
        case 0:
          *((s32 *) (((s8 *) D_00470824) + 4)) = 1;
          break;

        case 2:
          *((s32 *) (((s8 *) D_00470824) + 4)) = 3;
          break;
      }

      *((void **) (((s8 *) arg0) + 0x1C)) = (&FUN_00283ed0) == 0 ? (void *) 0 : (void *) &FUN_00283ed0;
    }
    else
    {
      goto loop_1;
    }
  }

}

