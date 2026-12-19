#include "m2c_prelude.h"

M2C_UNK FUN_0030d970();
extern f32 D_004703BC;

void FUN_0030db10(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  void *temp_s0;
  volatile unsigned char new_var2;
  temp_s0 = ((u8 *) arg0) + 0x30;
  FUN_0030d970(temp_s0);
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x14))) + D_004703BC;
  *((f32 *) (((s8 *) temp_s0) + 0x14)) = temp_f1;
  if (!(temp_f1 < (*((f32 *) (((s8 *) temp_s0) + 0x10)))))
  {
    new_var = (s8 *) temp_s0;
    *((s16 *) (new_var + 0xC)) = (s16) ((*((s16 *) (new_var + 0xC))) + 1);
    if ((*((s16 *) (new_var + 0xC))) < (*((s16 *) (new_var + 8))))
    {
      temp_f1 = *((f32 *) (new_var + 0x10));
      *((f32 *) (new_var + 0x14)) = (f32) ((*((f32 *) (new_var + 0x14))) - temp_f1);
      return;
    }
    ;
    *((s32 *) (((s8 *) arg0) + 0x1C)) = 0;
  }
}


