#include "m2c_prelude.h"

void enqueue_character_animation_event(u8 *arg0, u8 *arg1)
{
  s32 temp_a2_3;
  int temp_a2;
  s8 *new_var2;
  s8 *new_var4;
  s8 *new_var3;
  s8 *new_var;
  u16 temp_a2_2;
  u8 *temp_a1;
  u8 *temp_a1_2;
  u8 *temp_v1;
  new_var4 = (s8 *) arg0;
  temp_a2 = *((s8 *) (new_var4 + 0x1A8));
  new_var3 = (s8 *) arg1;
  if (temp_a2 < 8)
  {
    temp_v1 = ((u8 **)(arg0 + 0x180))[temp_a2];
    *((s8 *) (new_var4 + 0x1A8)) = (s8) (temp_a2 + 1);
    if ((*((u16 *) (((s8 *) arg1) + 0xA))) == 0x13)
    {
      *((u16 *) (new_var3 + 0xA)) = 3U;
    }
    *((u8 **) (((s8 *) temp_v1) + 0x20)) = arg1;
    new_var = (s8 *) temp_v1;
    temp_a1 = *((u8 **) (new_var4 + 0x1A0));
    new_var2 = (s8 *) temp_v1;
    if (temp_a1 != ((void *) 0))
    {
      *((u8 **) (((s8 *) temp_a1) + 0x28)) = temp_v1;
    }
    *((u8 **) (new_var2 + 0x2C)) = (u8 *) (*((u8 **) (new_var4 + 0x1A0)));
    *((s32 *) (new_var2 + 0x28)) = 0;
    *((u8 **) (new_var4 + 0x1A0)) = temp_v1;
    temp_a1_2 = *((u8 **) (new_var2 + 0x20));
    temp_a2_2 = *((u16 *) (((s8 *) temp_a1_2) + 8));
    if (temp_a2_2 & 0xF1)
    {
      *((u16 *) (((s8 *) temp_a1_2) + 8)) = (u16) (temp_a2_2 | 1);
    }
    temp_a2_3 = (*((u16 *) (((s8 *) (*((u8 **) (new_var + 0x20)))) + 8))) & 0x10F;
    switch (temp_a2_3)
    {
      case 0x1:
        *((s8 *) (new_var4 + 0x1A9)) = (s8) ((*((s8 *) (new_var4 + 0x1A9))) + 1);
        break;

      case 0x4:
        *((s8 *) (new_var4 + 0x1AA)) = (s8) ((*((s8 *) (new_var4 + 0x1AA))) + 1);
        break;

      case 0x2:
        *((s8 *) (new_var4 + 0x1AB)) = (s8) ((*((s8 *) (new_var4 + 0x1AB))) + 1);
        break;

      case 0x8:
        *((s8 *) (new_var4 + 0x1AC)) = (s8) ((*((s8 *) (new_var4 + 0x1AC))) + 1);
        break;

      case 0x100:
        *((s8 *) (new_var4 + 0x1AD)) = (s8) ((*((s8 *) (new_var4 + 0x1AD))) + 1);
        break;

    }

    *((s32 *) (new_var + 0x24)) = 1;
  }
}

