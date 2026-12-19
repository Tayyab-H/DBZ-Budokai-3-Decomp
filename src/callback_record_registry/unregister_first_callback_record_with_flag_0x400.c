#include "m2c_prelude.h"

extern s32 D_0047062C;
extern M2C_UNK D_0051CB70[];
extern M2C_UNK D_0051CC20[];
extern s32 D_0051C770[];

void release_pool_block();
void set_record_word_0x38_to_minus_one();

void unregister_first_callback_record_with_flag_0x400(s32 arg1)
{
  u8 *s0;
  u8 *s1;
  unsigned long new_var2;
  s32 i;
  s32 rec24;
  s32 rec28;
  s32 new_var;
  s0 = (u8 *) D_0051CB70;
  new_var2 = 0x0;
  if (s0 != ((u8 *) D_0051CC20))
  {
    do
    {
      if (((((*((s32 *) (s0 + 0x20))) & 0x400) != 0) ^ 1) == 0)
      {
        s1 = s0 + 0x30;
        if ((*((s32 *) (s0 + 0x30))) != 0)
        {
          release_pool_block(*((s32 *) (s0 + 0x30)));
        }
        if ((*((s32 *) (s1 + 0x8))) != 0)
        {
          set_record_word_0x38_to_minus_one(*((s32 *) (s1 + 0x8)));
        }
        for (i = 0; i < 0x100; i++)
        {
          if (D_0051C770[i] == (new_var = (s32) s0))
          {
            *((s32 *) ((*((s32 *) (s0 + 0x28))) + 0x24)) = *((s32 *) (s0 + 0x24));
            *((s32 *) ((*((s32 *) (s0 + 0x24))) + 0x28)) = *((s32 *) (s0 + 0x28));
            D_0051C770[i] = 0;
            D_0047062C -= 1;
            break;
          }
        }
        return;
      }
      s0 = *((u8 **) (s0 + 0x24));
    }
    while (s0 != ((u8 *) D_0051CC20));
  }
}




