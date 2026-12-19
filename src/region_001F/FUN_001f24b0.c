#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
extern s32 D_0047062C;
extern f32 D_0051CD24[];
extern s32 D_0051C770[];

void FUN_001f24b0(u8 *arg0)
{
  s32 i;
  u8 *s1;
  s32 new_var;
  u8 *n;
  u8 *q;
  s1 = arg0 + 0x30;
  if (!(D_0051CD24[0] <= 0.0f))
  {
    FUN_00208f70(*((u8 **) (s1 + 8)));
    if ((*((s32 *) ((*((u8 **) (s1 + 8))) + 0x38))) < 0)
    {
      i = 0;
      do
      {
        new_var = D_0051C770[i];
        if (new_var == ((s32) arg0))
        {
          *((u8 **) ((*((u8 **) (arg0 + 0x28))) + 0x24)) = *((u8 **) (arg0 + 0x24));
          *((u8 **) ((*((u8 **) (arg0 + 0x24))) + 0x28)) = *((u8 **) (arg0 + 0x28));
          *((s32 *) (((u8 *) D_0051C770) + (i << 2))) = 0;
          D_0047062C--;
          return;
        }
        i++;
      }
      while (i < 0x100);
    }
  }
}

