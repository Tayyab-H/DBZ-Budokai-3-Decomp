#include "m2c_prelude.h"

void FUN_00131560(s32, s32);
void FUN_001315c0(s32, s32);
void FUN_00131620(s32, s32);
void FUN_0012fbf0(s32, s32, s32, s32);
void FUN_0012ffc0(s32, s32, s32);
void FlushCache_0010a4e0(s32);
s32 allocate_pool_block(s32, s32, void *, s32);
void queue_from_spr_dma_transfer(s32, s32, s32, s32);
void queue_to_spr_dma_transfer(s32, s32, s32, s32);
void release_pool_block(s32);
extern s32 D_0045F4F0[];
extern s32 D_00470414;
extern s32 D_00470418;
extern s8 D_0047044C;
extern s32 D_0047046C;
extern s32 D_00470470;

void FUN_001313b0(void)
{
  s32 block;
  s32 cur;
  s32 remain;
  s32 chunk;
  void (*func)(s32, s32);

  block = allocate_pool_block(D_0047046C * 4, 0, D_0045F4F0, 0x704);
  FlushCache_0010a4e0(0);
  FUN_0012fbf0(block, 0, 0, 1);
  cur = block;
  remain = D_00470470;
  switch (D_0047044C)
  {
    case 0:
      func = FUN_00131620;
      break;
    case 1:
      remain = (D_00470414 * D_00470418) * 3;
      func = FUN_001315c0;
      break;
    case 2:
    case 10:
      func = FUN_00131560;
      break;
  }
  chunk = 0x1E00;
loop:
  {
    queue_to_spr_dma_transfer(0, cur, chunk >> 4, 1);
    func(0, chunk);
    queue_from_spr_dma_transfer(cur, 0x2000, (s32)chunk >> 4, 1);
    cur += chunk & ~0xF;
    remain -= chunk;
    if (remain > 0)
    {
      if (remain < chunk)
        chunk = remain;
      goto loop;
    }
  }
  FUN_0012ffc0(block, 0, 0);
  release_pool_block(block);
}
