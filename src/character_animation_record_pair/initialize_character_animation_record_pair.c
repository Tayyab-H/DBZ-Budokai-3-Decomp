#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();

void initialize_character_animation_record_pair(u8 *arg0)
{
  s32 buf1[4];
  s32 buf2[4];
  *((s32 *) (((s8 *) arg0) + 0x186C)) = 0;
  buf1[0] = 0;
  buf1[1] = 0xFFFF;
  buf1[2] = 0;
  buf1[3] = 0;
  memcpy_00125740(arg0 + 0x1870, buf1, 0x10);
  buf2[0] = 0;
  buf2[1] = 0xFFFF;
  buf2[2] = 0;
  buf2[3] = 0;
  memcpy_00125740(arg0 + 0x1880, buf2, 0x10);
}

