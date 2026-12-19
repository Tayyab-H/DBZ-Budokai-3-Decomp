#include "m2c_prelude.h"

s32 advance_pseudorandom_state();

void FUN_001ef880(void *arg0, void *arg1)
{
  s8 *new_var2;
  int new_var;
  *((s32 *) (((s8 *) arg0) + 8)) = advance_pseudorandom_state((*((u8 *) (((s8 *) arg1) + 3))) & 0x1F);
  *((u8 *) (((s8 *) arg0) + 0x40)) = (u8) (*((u8 *) (((s8 *) arg1) + 7)));
  *((u8 *) (((s8 *) arg0) + 0x41)) = (u8) (*((u8 *) (((s8 *) arg1) + 6)));
  *((u8 *) (((s8 *) arg0) + 0x42)) = (u8) (*((u8 *) (((s8 *) arg1) + 5)));
  *((u8 *) (((s8 *) arg0) + 0x43)) = (u8) (*((u8 *) (((s8 *) arg1) + ((unsigned long long) 3))));
  *((u8 *) (((s8 *) arg0) + 0x44)) = (u8) (*((u8 *) (((s8 *) arg1) + 2)));
  *((u8 *) (((s8 *) arg0) + 0x45)) = (u8) (*((u8 *) (((s8 *) arg1) + 1)));
  *((s16 *) (((s8 *) arg0) + 0x46)) = advance_pseudorandom_state((*((u8 *) (((s8 *) arg1) + 1))) & 0x1F);
  new_var2 = (s8 *) arg1;
  *((s32 *) (((s8 *) arg0) + 0x48)) = advance_pseudorandom_state((*((u8 *) (new_var2 + 2))) & 0x1F);
  new_var = *((u8 *) (new_var2 + 5));
  *((s32 *) (((s8 *) arg0) + 0x4C)) = advance_pseudorandom_state(new_var & 0x1F);
  *((s32 *) (((s8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x50))) + 1);
}

