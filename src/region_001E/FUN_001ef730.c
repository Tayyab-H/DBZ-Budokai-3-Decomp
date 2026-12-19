#include "m2c_prelude.h"
s32 advance_pseudorandom_state(s32);
void *memcpy_00125740(void *, const void *, s32);
void *memset_001258f8(void *, s32, s32);
extern u8 D_004696F0[];
void FUN_001ef730(u8 *arg0)
{
  s32 count;
  int new_var;
  s32 index;
  u8 *ptr;
  s32 prev;
  u8 old;
  int saved;
  s32 value;
  u8 *dest;
  unsigned char random;
  memcpy_00125740(arg0, D_004696F0, 8);
  *((s32 *) (arg0 + 0xC)) = advance_pseudorandom_state(0x20) + 1;
  memset_001258f8(arg0 + 0x10, 0, 0x20);
  if ((ptr && ptr) && ptr)
  {
  }
  count = 0xD650;
  ptr = arg0 + 0x30;
  index = 0;
  while ((count--) != 0)
  {
    dest = (0, arg0 + index);
    old = *ptr;
    index += 1;
    saved = dest[0x20];
    index &= 0xF;
    old = *ptr;
    ptr++;
    dest[0x20] = saved + old;
  }

  advance_pseudorandom_state(0x20);
  count = 0xD660;
  index = 0;
  ptr = arg0 + 0x20;
  prev = 0;
  while ((count--) != 0)
  {
    old = *ptr;
    saved = prev & 0xFF;
    random = advance_pseudorandom_state((saved & 0xF) + 8);
    prev = old;
    dest = arg0 + index;
    new_var = prev - saved;
    value = (new_var + ((u8) (((random & 0xFFFFu) & 0xFFFFu) & 0xFFFFu))) & 0xFF;
    index += 1;
    *ptr = value;
    ptr++;
    index &= 0xF;
    dest[0x10] = dest[0x10] + ((u8) value);
  }

}


