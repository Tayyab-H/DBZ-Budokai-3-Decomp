#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK set_tcb_callback_slot_source();
extern void *D_004708D0;
extern void FUN_002a6210();

void FUN_002a6db0(void *arg0)
{
  void *var_v1;
  void *temp_a0;
  s8 *new_var;
  void *temp_s1;
  temp_s1 = D_004708D0;
  temp_a0 = *((void **) (((s8 *) temp_s1) + 0x38));
  if ((*((s16 *) (((s8 *) temp_a0) + 4))) == 3)
  {
    new_var = (s8 *) temp_s1;
    *((void **) (new_var + 0x38)) = (void *) (*((void **) (((s8 *) temp_a0) + 0x40)));
    *((s32 *) (new_var + 0x3C)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) temp_a0) + 0x40)))) + 0x50)));
    *((void **) (((s8 *) temp_a0) + 0x40)) = (void *) 0;
    release_file_request(temp_a0, 0);
    *((s32 *) (new_var + 0xD4)) = 0;
    set_tcb_callback_slot_source(*((s32 *) (new_var + 0)), *((s32 *) (new_var + 0x3C)));
    var_v1 = &FUN_002a6210;
    if ((&FUN_002a6210) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

