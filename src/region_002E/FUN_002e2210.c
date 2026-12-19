#include "m2c_prelude.h"

void * allocate_pool_block();
M2C_UNK memset_001258f8();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046F418[0x40];
extern void *D_0047093C;

void FUN_002e2210(void)
{
  if (D_0047093C != ((void *) 0))
  {
    release_pool_block(D_0047093C);
  }
  D_0047093C = allocate_pool_block(0x14, 0, &D_0046F418, 0x3C);
  memset_001258f8(D_0047093C, 0, 0x14);
  *((s32 *) (((s8 *) D_0047093C) + 8)) = 0;
  *((s32 *) (((s8 *) D_0047093C) + 0xC)) = -1;
  *((s32 *) (((s8 *) D_0047093C) + 0x10)) = 0;
}

