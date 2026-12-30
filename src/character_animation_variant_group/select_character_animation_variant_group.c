#include "m2c_prelude.h"
u32 advance_pseudorandom_state(s32);
void *memset_001258f8(void *, s32, u32);
extern s8 D_00469468[];
s32 select_character_animation_variant_group(u8 *arg0)
{
  s8 flags[3];
  u8 *p;
  s32 id;
  s32 offset;
  s32 n;
  s32 group;
  s32 j;
  s32 choice;
  s32 count;
  s8 *row;
    s8 *flag;
  p = *((u8 **) (arg0 + 0x1354));
  memset_001258f8(flags, 0, 3);
  if ((*((s32 *) (p + 0x1CFC))) == 0x23)
  {
    n = *((s32 *) (p + 0xBA4));
    if ((n > 0) && (n < 4))
    {
      flags[(*((s32 *) (p + 0xBA4))) - 1] = 1;
    }
  }
  else
  {
    count = (n = 0);
    do
    {
      flag = (p + n) + 0x1D04;
      row = (s8 *) flag;
      id = *row;
      if ((id != (-1)) && (((*((s16 *) (((*((u8 **) (p + 0x1CF8))) + count) + 0xD4))) == 0) || ((*((s8 *) ((p + n) + 0x1FDC))) != 0)))
      {
        group = 0;
        flag = flags;
        row = D_00469468;
        do
        {
          j = 0;
          if ((*flag) == 0)
          {
            do
            {
              if (id == row[j])
              {
                *flag = 1;
              }
              j++;
            }
            while (j < 4);
          }
          group++;
          flag++;
          row += 4;
        }
        while (group < 3);
      }
      n++;
      count += 0x14;
    }
    while (n < 8);
  }
  count = (advance_pseudorandom_state(0x20) / 10U) % 3U;
  choice = -1;
  do
  {
    choice = (choice + 1) % 3;
    if (flags[choice] != 0)
    {
      do
      {
        choice = (choice + 1) % 3;
      }
      while (flags[choice] != 0);
    }
    count--;
  }
  while (count >= 0);
  return choice + 1;
}



