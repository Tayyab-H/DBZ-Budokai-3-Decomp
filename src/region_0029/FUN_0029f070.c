#include "m2c_prelude.h"

void FUN_0029f070(void *arg0, f32 fparg0)
{
  f32 *new_var;
  s32 temp_a1;
  float new_var3;
  float new_var2;
  void *temp_a2;
  new_var2 = 1.0f;
  *((f32 *) (((s8 *) arg0) + 0x28)) = (f32) ((*((f32 *) (((s8 *) arg0) + 0x28))) + new_var2);
  temp_a1 = *((s64 *) (((s8 *) arg0) + 0x18));
  temp_a2 = ((u8 *) arg0) + 8;
  switch (temp_a1)
  {
    ;
    case 0:
      if (!((*((f32 *) (((s8 *) temp_a2) + 0xC))) < (*((f32 *) (((s8 *) arg0) + 8)))))
    {
      *((s32 *) (((s8 *) arg0) + 0x24)) = 1;
      *((s32 *) (((s8 *) temp_a2) + 0x10)) = (s32) ((*((s32 *) (((s8 *) temp_a2) + 0x10))) + 1);
    }
      *((f32 *) (((s8 *) temp_a2) + 0xC)) = (f32) ((*((f32 *) (((s8 *) temp_a2) + 0xC))) + fparg0);
      return;
      ;

    case 1:
      new_var2 = *((f32 *) (((s8 *) temp_a2) + 8));
      if ((!(new_var2 < 0.0f)) && (!(((*((f32 *) (((s8 *) temp_a2) + 0xC))) - (*((f32 *) (((s8 *) arg0) + 8)))) <= new_var2)))
    {
      *((s32 *) (((s8 *) arg0) + 0x24)) = 0;
      *((s32 *) (((s8 *) temp_a2) + 0x10)) = (s32) ((*((s32 *) (((s8 *) temp_a2) + 0x10))) + 1);
    }
      *((f32 *) (((s8 *) temp_a2) + 0xC)) = (f32) ((*((f32 *) (((s8 *) temp_a2) + 0xC))) + fparg0);
      return;

    case 2:
      if (!((((*((f32 *) (((s8 *) temp_a2) + (((((((((0xC & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu)))) - (*((f32 *) (((s8 *) arg0) + 8)))) - (*((f32 *) (((s8 *) temp_a2) + 8)))) <= (*((f32 *) (((s8 *) temp_a2) + 4)))))
    {
      *((s32 *) (((s8 *) temp_a2) + 0x10)) = (s32) (temp_a1 + 1);
    }
      *((f32 *) (((s8 *) temp_a2) + 0xC)) = (f32) ((*((f32 *) (((s8 *) (((u8 *) arg0) + 8)) + 0xC))) + fparg0);

  }

  return;
  *((s32 *) (((s8 *) arg0) + 0x24)) = 0;
}





