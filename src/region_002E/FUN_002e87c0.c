#include "m2c_prelude.h"

void FUN_002e87c0(void *arg0, s64 arg1)
{
  u8 *temp_a1;
  int new_var;
  s16 idx;
  idx = (s16) arg1;
  temp_a1 = ((u8 *) arg0) + (idx * 0xC);
  *((s8 *) (((s8 *) arg0) + 0xB64)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x258)));
  *((s8 *) (((s8 *) arg0) + 0xB65)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x259)));
  *((s8 *) (((s8 *) arg0) + 0xB66)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x25A)));
  *((s8 *) (((s8 *) arg0) + 0xB67)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x25B)));
  *((s8 *) (((s8 *) arg0) + 0xB68)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x25C)));
  *((s8 *) (((s8 *) arg0) + 0xB69)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x25D)));
  new_var = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x25E)));
  *((s8 *) (((s8 *) arg0) + 0xB6A)) = new_var;
  *((s8 *) (((s8 *) arg0) + 0xB6B)) = (s8) (*((s8 *) (((s8 *) temp_a1) + 0x25F)));
  *((s32 *) (((s8 *) arg0) + 0xB6C)) = (s32) (*((s32 *) (((s8 *) temp_a1) + 0x260)));
}


