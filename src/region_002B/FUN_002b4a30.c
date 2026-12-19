#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
s32 get_scene_runtime_mode();
M2C_UNK retire_tcb_record();
extern void *D_00470900;

void FUN_002b4a30(s32 arg0)
{
  int new_var;
  void *new_var2;
  if ((get_scene_runtime_mode() != 0) && ((*((s16 *) (((s8 *) (*((void **) (((s8 *) D_00470900) + 4)))) + 4))) == 3))
  {
    new_var2 = D_00470900;
    *((s32 *) (((s8 *) D_00470900) + 0x2C)) = 1;
    dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((void **) (((s8 *) D_00470900) + (new_var = 0))))) + 0x54)), new_var2);
    *((s32 *) (((s8 *) D_00470900) + 0x10)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) D_00470900) + 0)))) + 0x54)));
    dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((void **) (((s8 *) D_00470900) + 4)))) + 0x54)));
    *((s32 *) (((s8 *) D_00470900) + 0x14)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) D_00470900) + 4)))) + 0x54)));
    retire_tcb_record(arg0);
  }
}


