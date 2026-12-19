#include "m2c_prelude.h"

void * allocate_pool_block();
M2C_UNK memset_001258f8();
M2C_UNK release_pool_block();
extern char D_0046EAE8[];
extern void *D_004708D0;
extern s8 D_004E6560[];
extern s8 D_00511450[];

void FUN_002a80d0(void)
{
  s8 *base;
  s8 *p;
  s8 *new_var;
  if (D_004708D0 != ((void *) 0))
  {
    release_pool_block(D_004708D0);
    D_004708D0 = (void *) 0;
  }
  D_004708D0 = allocate_pool_block(0x150, 0, D_0046EAE8, 0xC3C);
  memset_001258f8(D_004708D0, 0, 0x150);
  new_var = D_004E6560 + D_00511450[0] * 0x1210;
  base = (s8 *) D_004708D0;
  p = new_var;
  *((s32 *) (base + 0x130)) = -1;
  *((s32 *) (base + 0x134)) = (s32) (*((s8 *) (p + 0x1261)));
  *((s32 *) (base + 0x138)) = (s32) (*((s8 *) (p + 0x1262)));
  *((s32 *) (base + 0x13C)) = (s32) (*((s8 *) (p + 0x1263)));
  *((s32 *) (base + 0x140)) = -1;
  *((s32 *) (base + 0x124)) = -1;
  *((s32 *) (base + 0xFC)) = 0;
  *((s32 *) (base + 0xF8)) = 0;
  *((s32 *) (base + 0x100)) = -1;
  *((s32 *) (base + 0x104)) = -1;
  *((s32 *) (base + 0x108)) = -1;
  *((s32 *) (base + 0x10C)) = -1;
  base = (s8 *) D_004708D0;
  p = base;
  *((s32 *) (p + 0x4C)) = 0;
  *((s32 *) (base + 0x50)) = 0;
  *((s32 *) (base + 0x54)) = 0;
  *((s32 *) (base + 0x58)) = 0;
  *((s32 *) (base + 0x64)) = 0;
  *((s32 *) (base + 0x68)) = 0;
}


