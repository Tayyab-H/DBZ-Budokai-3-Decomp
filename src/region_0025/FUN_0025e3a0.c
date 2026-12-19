#include "m2c_prelude.h"

M2C_UNK FUN_0020ebf0();
M2C_UNK retire_tcb_record();
extern s8 D_004703F4;
extern void *D_00470570;

void FUN_0025e3a0(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  f32 var_f1;
  s32 var_v0;
  void *new_var2;
  unsigned char new_var3;
  new_var2 = ((u8 *) arg0) + 0x30;
  if (D_00470570 != ((void *) 0))
  {
    var_v0 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v0 = 0;
  }
  new_var = (s8 *) new_var2;
  if ((var_v0 == 0) && ((*((f32 *) (((s8 *) new_var2) + 8))) != (-1.0f)))
  {
    if (((D_004703F4 && D_004703F4) && D_004703F4) != 0U)
    {
    }
    if (D_00470570 != ((void *) 0))
    {
      var_f1 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
    }
    else
    {
      new_var2 = new_var2;
      var_f1 = (D_004703F4 != 3) ? 1.0f : 1.2f;
      new_var = (s8 *) new_var2;
    }
    temp_f1 = (*((f32 *) (((s8 *) new_var2) + 4))) + var_f1;
    *((f32 *) (new_var + 4)) = temp_f1;
    if (!(temp_f1 < (*((f32 *) (new_var + 8)))))
    {
      retire_tcb_record();
    }
  }
  FUN_0020ebf0(*((s32 *) (((s8 *) arg0) + 0x30)));
}




