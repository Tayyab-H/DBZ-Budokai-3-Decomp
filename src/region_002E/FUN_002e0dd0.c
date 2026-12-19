#include "m2c_prelude.h"

M2C_UNK FUN_001ef510();
s32 allocate_pool_block();
M2C_UNK memcpy_00125740();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046F3C8[];
extern s8 D_004B4B63[];
extern s8 D_0058F680[];

void FUN_002e0dd0(void)
{
  s32 temp_v0;
  char new_var;
  temp_v0 = allocate_pool_block(0xD680, 0, &(*D_0046F3C8), 0x733);
  new_var = ((*D_004B4B63) & 0xFFu) & 0xFFFFu;
  memcpy_00125740(temp_v0, (&(*D_0058F680)) - (-(new_var * 0xD680)), 0xD680);
  FUN_001ef510(temp_v0, 0xD680);
  release_pool_block(temp_v0);
}



