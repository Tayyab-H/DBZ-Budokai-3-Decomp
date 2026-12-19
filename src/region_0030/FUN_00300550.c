#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();

void FUN_00300550(u8 *arg0)
{
  f32 temp_f3;
  f32 temp_f2;
  u8 *temp_a2;
  void *temp_v1;
  u8 *temp_v1_2;
  temp_a2 = arg0 + 0x30;
  temp_v1 = *((void **) (((s8 *) arg0) + 0x48));
  *((f32 *) (((s8 *) temp_v1) + 0xC)) = (f32) ((*((f32 *) (((s8 *) temp_v1) + 0xC))) + (*((f32 *) (((s8 *) arg0) + 0x40))));
  temp_f2 = (f32) (*((s32 *) (((s8 *) arg0) + 0x44)));
  temp_v1_2 = *((void **) (((s8 *) arg0) + 0x48));
  temp_f3 = *((f32 *) (((s8 *) arg0) + 0x38));
  if (!(((*((f32 *) (((s8 *) temp_v1_2) + 0xC))) * temp_f2) <= (temp_f3 * temp_f2)))
  {
    *((f32 *) (((s8 *) temp_v1_2) + 0xC)) = temp_f3;
    temp_v1 = arg0 + 0x30;
    *((s8 *) (((s8 *) (*((void **) (((s8 *) temp_v1) + 0x18)))) + 4)) = 1;
    retire_tcb_record(arg0, temp_v1_2 + 0xC, temp_a2);
  }
}




