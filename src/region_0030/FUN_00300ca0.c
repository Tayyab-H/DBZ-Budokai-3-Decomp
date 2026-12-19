#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern f32 D_004703BC;
extern void *D_00470974;

void FUN_00300ca0(void *arg0)
{
  s8 *new_var;
  f32 temp_f0;
  f32 temp_f1;
  void *temp_v1;
  ;
  new_var = ((s8 *) arg0) + 0x30;
  temp_f1 = ((f32) (*((s32 *) (((s8 *) arg0) + 0x30)))) * D_004703BC;
  temp_v1 = ((u8 *) (*((s32 *) (((s8 *) D_00470974) + 0x40)))) + 0x30;
  if (!(temp_f1 <= ((f32) (*((s32 *) (((s8 *) arg0) + 0x34))))))
  {
    *((f32 *) (((s8 *) temp_v1) + 4)) = 1.0f;
    retire_tcb_record();
  }
  else
  {
    *((f32 *) (((s8 *) temp_v1) + 4)) = (f32) (temp_f1 / ((f32) (*((s32 *) (((s8 *) arg0) + 0x34)))));
  }
  *((s32 *) (((s8 *) arg0) + 0x30)) = (s32) ((*((s32 *) new_var)) + 1);
}


