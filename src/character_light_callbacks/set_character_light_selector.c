#include "m2c_prelude.h"

void set_character_light_selector(void *arg0, s32 arg1)
{
  s8 *new_var;
  s8 *new_var2;
  u16 temp_a1;
  int new_var3;
  char new_var4;
  void *temp_a0;
  if (arg0 != ((void *) 0))
  {
    temp_a1 = 0;
    new_var2 = (s8 *) arg0;
    *((s32 *) (new_var2 + 8)) = temp_a1;
    if ((arg1 >= temp_a1) && (arg1 < 6))
    {
      *((s32 *) ((new_var = new_var2) + 8)) = (s32) (0x100 << arg1);
      temp_a1 = (u16) (*((s32 *) (new_var2 + 8)));
      temp_a0 = *((void **) new_var2);
      if (temp_a1 & 0x30)
      {
        new_var4 = 0xFFu;
        *((u16 *) (((s8 *) temp_a0) + 0x32)) = (u16) (((*((u16 *) (((s8 *) temp_a0) + 0x32))) & new_var4) & 0xFFCF);
      }
      *((u16 *) (((s8 *) temp_a0) + 0x32)) = (u16) (new_var3 = (*((u16 *) (((s8 *) temp_a0) + 0x32))) | temp_a1);
    }
  }
}


