#include "m2c_prelude.h"

M2C_UNK FUN_002400e0();
M2C_UNK release_pool_block();
extern void *D_0046FDFC;
extern struct { s32 pad[2]; s32 *ptr; } D_0046A470;

void FUN_0021ccf0(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s8 *temp_s1;
  volatile struct { s32 pad[2]; s32 *ptr; } *base = &D_0046A470;

  temp_a0 = *base->ptr;
  temp_s1 = D_0046FDFC;
  if (temp_a0 != 0) {
    release_pool_block(temp_a0);
    *base->ptr = 0;
  }
  temp_a0_2 = *(s32 *)(temp_s1 + 0xE80);
  if (temp_a0_2 != 0) {
    release_pool_block(temp_a0_2);
    *(s32 *)(temp_s1 + 0xE80) = 0;
  }
  temp_a0_3 = *(s32 *)(temp_s1 + 0xE5C);
  if (temp_a0_3 != 0) {
    release_pool_block(temp_a0_3);
    *(s32 *)(temp_s1 + 0xE5C) = 0;
  }
  *(s32 *)(temp_s1 + 0xE64) = 0;
  *(s32 *)(temp_s1 + 0xE6C) = 0;
  FUN_002400e0();
}
