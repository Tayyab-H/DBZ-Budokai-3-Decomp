#include "m2c_prelude.h"

void FUN_001ef510(void *, s32);
void FUN_001f0810(s32, s32);
void FUN_001f0830(s32, s32);
void FUN_002dfbc0(void);
s32 FUN_002e3ed0(void);
void *allocate_pool_block(s32, s32, void *, s32);
void memcpy_00125740(void *, void *, s32);
void release_pool_block(void *);
extern char D_0046F3C8[];
extern u8 *D_00470934;
extern s8 D_004B4B63[];
extern u8 D_0058F680[];
extern void FUN_002d9de0();
extern void FUN_002dea00();

static inline void helper(void)
{
  u8 *g = D_00470934;
  *(void **)(g + 0x34C) = (void *)FUN_002d9de0;
  *(s32 *)(g + 0x388) = 0;
  *(s32 *)(g + 0x38C) = 0;
  FUN_001f0830(5, 0);
  FUN_001f0810(0xA, 0);
}
typedef struct { u8 pad[0x1C]; void *cb; } S0;
void FUN_002deff0(S0 *arg0)
{
  void *p;
  void *f;
  u8 *g;
  s32 v;
  FUN_002dfbc0();
  v = FUN_002e3ed0();
  switch (v) {
  case 4:
      p = allocate_pool_block(0xD680, 0, D_0046F3C8, 0x733);
      memcpy_00125740(p, D_0058F680 + *D_004B4B63 * 0xD680, 0xD680);
      FUN_001ef510(p, 0xD680);
      release_pool_block(p);
    break;
  case 5:
  case 3:
    break;
  default:
      return;
  }
  arg0->cb = FUN_002dea00 == 0 ? 0 : (void *)FUN_002dea00;
  helper();
}
