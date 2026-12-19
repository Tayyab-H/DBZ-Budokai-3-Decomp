#include "m2c_prelude.h"

extern s32 D_0047062C;
extern M2C_UNK D_0051CB70[];
extern M2C_UNK D_0051CC20[];
extern s32 D_0051C770[];

void release_pool_block();
void set_record_word_0x38_to_minus_one();

void FUN_001f3ec0(s32 arg1)
{
  u8 *s0;
  u8 *s1;
  s32 i;
  s32 rec24;
  s32 rec28;
  s32 new_var;
  s0 = (u8 *) D_0051CB70;
  if (s0 != ((u8 *) D_0051CC20))
  {
    do
    {
      if (((*((s32 *) (s0 + 0x20))) & 0x4800) == 0x4800)
      {
        s1 = s0 + 0x30;
        if ((*((s32 *) (s0 + 0x44))) != 0)
        {
          release_pool_block(*((s32 *) (s0 + 0x44)));
        }
        if ((*((s32 *) (s1 + 0xC))) != 0)
        {
          release_pool_block(*((s32 *) (s1 + 0xC)));
        }
        if ((*((s32 *) (s1 + 0x10))) != 0)
        {
          set_record_word_0x38_to_minus_one(*((s32 *) (s1 + 0x10)));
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

      }
      s0 = *((u8 **) (s0 + 0x24));
    }
    while (s0 != ((u8 *) D_0051CC20));
  }
}

