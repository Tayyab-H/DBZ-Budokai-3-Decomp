#include "m2c_prelude.h"

s64 FUN_002c04a0();
M2C_UNK dispatch_registered_resource_format();
extern void *D_004707E0;
extern void FUN_0026d150();

void FUN_0026d230(void *arg0)
{
  s32 new_var[2];
  M2C_UNK *var_v1;
  void *new_var2;
  var_v1 = ((s8 *) arg0) + 0x30;
  if ((*((s16 *) (((s8 *) (*((void **) (((s8 *) D_004707E0) + 8)))) + 4))) == 3)
  {
    if ((((s64) (FUN_002c04a0(*((s32 *) (((s8 *) D_004707E0) + 0x20)), D_004707E0) << 0x30)) >> 0x30) != 1)
    {
      new_var[1] = (new_var[0] = 0);
      do
      {
        dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((void **) (((u8 *) D_004707E0) + new_var[1])))) + 0x54)));
        new_var[0] += 1;
        new_var[1] += 4;
      }
      while (new_var[0] < 3);
      *((s32 *) (((s8 *) D_004707E0) + 0x24)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) D_004707E0) + 0)))) + 0x54)));
      *((s32 *) (((s8 *) D_004707E0) + 0x28)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) D_004707E0) + 4)))) + 0x54)));
      *((s32 *) (((s8 *) D_004707E0) + 0x2C)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) D_004707E0) + 8)))) + 0x54)));
      *((void **) (((s8 *) arg0) + 0x1C)) = (&FUN_0026d150) == 0 ? (void *) 0 : (void *) (&FUN_0026d150);
      *((s32 *) var_v1) = 0;
    }
    var_v1 = (M2C_UNK *) (&FUN_0026d150);
  }
}




