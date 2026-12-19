#include "m2c_prelude.h"

M2C_UNK FUN_00133b50();
M2C_UNK FUN_002bffd0();
M2C_UNK queue_zbuf_register_update();
extern void FUN_002c02c0();

void FUN_002c0220(void *arg0)
{
  void *var_v1;
  s32 temp_a0;
  void *temp_s0;
  temp_s0 = ((u8 *) arg0) + 0x30;
  if (!((*((u16 *) (((s8 *) arg0) + 0x3A))) & 1))
  {
    FUN_00133b50(0, 0);
  }
  if ((*((u16 *) (((s8 *) temp_s0) + 0xA))) & 2)
  {
    queue_zbuf_register_update(0, 1);
  }
  FUN_002bffd0(temp_s0, 0);
  queue_zbuf_register_update(0, 0);
  temp_a0 = *((s64 *) (((s8 *) temp_s0) + 0xC));
  if ((*((s32 *) (((s8 *) temp_s0) + 0x10))) != temp_a0)
  {
    var_v1 = (void *) FUN_002c02c0;
    *((s32 *) (((s8 *) temp_s0) + (0x10 & 0xFFFFFFFFu))) = temp_a0;
    if (((void *) FUN_002c02c0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((void **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

