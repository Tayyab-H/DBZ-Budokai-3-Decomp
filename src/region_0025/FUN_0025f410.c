#include "m2c_prelude.h"

s32 FUN_0020ef80();
void FUN_0020f200(s8 arg0, f32 arg1);
M2C_UNK FUN_0020f300();
extern void FUN_0025f3a0();

s32 FUN_0025f410(void *arg0, void *arg1)
{
  s32 temp_a2;
  unsigned char new_var3;
  s8 temp_v0;
  s32 new_var2;
  void *temp_v1;
  s8 *new_var;
  new_var = (s8 *) arg0;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var2 = *((s32 *) (((s8 *) temp_v1) + 4));
  temp_a2 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var3 = 0xFFFF;
  *((s8 *) (new_var + 0x2A)) = ((s8) (*((s32 *) (((s8 *) temp_v1) + 8)))) & new_var3;
  *((s8 *) (new_var + 0x2B)) = (s8) temp_a2;
  *((void **) (new_var + 0x10)) = (void *) (&FUN_0025f3a0);
  FUN_0020f300(*((s8 *) (new_var + 0x2A)), new_var2, temp_a2);
  FUN_0020f200(*((s8 *) (new_var + 0x2A)), 0.0f);
  if (FUN_0020ef80(*((s8 *) (new_var + 0x2A)), 1) != 0)
  {
    temp_v0 = *((s8 *) (new_var + 0x2B));
    if (temp_v0 > 0)
    {
      *((s8 *) (new_var + 0x2B)) = (s8) (temp_v0 - 1);
      if ((*((s8 *) (new_var + 0x2B))) == 0)
      {
        *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
        return 1;
      }
      new_var++;
    }
  }
  if (new_var)
  {
    new_var--;
    return 3;
  }
  else
  {
    return 3;
  }
}





