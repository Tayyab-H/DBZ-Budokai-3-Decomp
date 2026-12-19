#include "m2c_prelude.h"

M2C_UNK FUN_0020a740();
s32 FUN_0020a780();
M2C_UNK FUN_0020a7f0();
M2C_UNK retire_tcb_record();
extern s8 D_004703F4;
extern void *D_00470570;

void FUN_0025e5a0(void *arg0)
{
  s8 *new_var;
  f32 var_f1;
  s32 var_v0;
  void *temp_s0;
  temp_s0 = ((u8 *) arg0) + 0x30;
  if (D_00470570 != ((void *) 0))
  {
    var_v0 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v0 = 0;
  }
  new_var = (s8 *) temp_s0;
  if ((var_v0 == 0) && ((*((f32 *) (new_var + 8))) != (-1.0f)))
  {
    if (D_00470570 != ((void *) 0))
    {
      var_f1 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
    }
    else
    {
      if (D_004703F4 != 3)
      {
        var_f1 = 1.0f;
      }
      else
      {
        var_v0 = (var_f1 = 1.2f);
      }
      var_f1 = var_f1;
      temp_s0 = ((u8 *) arg0) + 0x30;
    }
    *((f32 *) (((s8 *) temp_s0) + 4)) = (f32) ((*((f32 *) (new_var + 4))) + var_f1);
    if ((FUN_0020a780(*((s32 *) (((s8 *) arg0) + 0x30))) != 0) || (!((*((f32 *) (new_var + 4))) < (*((f32 *) (((s8 *) temp_s0) + 8))))))
    {
      FUN_0020a7f0(*((s32 *) (((s8 *) arg0) + 0x30)));
      retire_tcb_record(arg0);
    }
  }
  FUN_0020a740(*((s32 *) (((s8 *) arg0) + 0x30)));
}


