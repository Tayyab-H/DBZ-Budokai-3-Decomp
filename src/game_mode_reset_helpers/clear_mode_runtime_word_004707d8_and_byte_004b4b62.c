#include "m2c_prelude.h"

extern s32 D_004707D8;
extern s8 D_004B4B62[];

void clear_mode_runtime_word_004707d8_and_byte_004b4b62(void)
{
  unsigned short new_var;
  D_004707D8 = 0;
  (*D_004B4B62) = (new_var = 0);
}

