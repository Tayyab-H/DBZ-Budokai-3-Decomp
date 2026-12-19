#include "m2c_prelude.h"

void *allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(void *, s32, s32);
void *register_tcb(void *, s32, s32, s32, s32, void *);
extern char D_0046F748[];
extern char D_0046F738[];
extern void *D_0047096C;
extern void FUN_002f2350();

typedef struct { u16 a[6]; } Row;

void *FUN_002f26e0(void)
{
  u8 *p;
  u8 *t;
  s32 i;
  void *g = D_0047096C;
  *(void **)((u8 *)g + 0x18) = t = register_tcb(FUN_002f2350, 0, 0x4000, 8, 2, D_0046F738);
  *(void **)(t + 0x30) = p = allocate_pool_block(0x174, 0, D_0046F748, 0xB1);
  memset_001258f8(p, 0, 0x174);
  *(s32 *)(p + 0x11C) = 0x43700000;
  *(s32 *)(p + 0x120) = 0x42A00000;
  i = 0;
  do {
    *(u16 *)(p + 0x128) = 0xFFFF;
    *(u16 *)(p + 0x12A) = 0xFFFF;
    *(u16 *)(p + 0x12C) = 0xFFFF;
    *(u16 *)(p + 0x12E) = 0xFFFF;
    *(u16 *)(p + 0x130) = 0xFFFF;
    *(u16 *)(p + 0x132) = 0xFFFF;
    i += 6;
    p += 0xC;
  } while (i < 0x24);
  return t;
}
