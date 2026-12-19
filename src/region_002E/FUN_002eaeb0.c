#include "m2c_prelude.h"

extern void *D_00470958;

void FUN_002eaeb0(void)
{
  s8 *new_var2;
  s8 *new_var;
  M2C_UNK (*temp_v1)();
  int new_var4;
  void *new_var5;
  int new_var3;
  void *temp_s0;
  temp_s0 = D_00470958;
  new_var3 = !((*((s8 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0x18)))) + 0))) & 4);
  if (new_var3)
  {
    new_var5 = D_00470958;
    new_var2 = (s8 *) temp_s0;
    new_var4 = 0;
    do
    {
      *((s32 *) (new_var2 + 0x20)) = (s32) ((*((s32 *) (new_var2 + 0x20))) + 1);
      if ((*((s8 *) (((s8 *) (*((void **) (new_var2 + 0x18)))) + 0))) & 1)
      {
        *((s32 *) (new_var2 + 0x48)) = (s32) ((*((s32 *) (new_var2 + 0x48))) + 1);
        new_var2 = new_var5;
      }
      new_var = new_var2;
      *((void **) (new_var + 0x18)) = (void *) (((u8 *) (*((void **) (new_var + 0x18)))) + 8);
      temp_v1 = *((M2C_UNK (**)()) (((s8 *) (*((void **) (new_var + 0x18)))) + 4));
      temp_s0 = new_var2;
      if (temp_v1 != ((void *) 0))
      {
        temp_v1();
      }
    }
    while (new_var4, !((*((s8 *) (((s8 *) (*((void **) (new_var2 + 0x18)))) + 0))) & 4));
    new_var4 = 0;
  }
}






