#include "m2c_prelude.h"

typedef struct PoolBlock {
  volatile s32 size;
  s32 unk4;
  struct PoolBlock *prev;
  struct PoolBlock *next;
  s32 unk10;
  struct PoolBlock *owner;
  struct PoolBlock *volatile link;
} PoolBlock;

PoolBlock *claim_pool_block(PoolBlock *p, s32 len, s32 high)
{
  s32 keep;
  PoolBlock *old;

  if (p->size <= len + 0x40)
  {
    p->size = -p->size;
    p->link->unk10 = 0;
    return p;
  }
  old = p->link;
  if (high == 0)
  {
    keep = len;
    len = p->size - len - 0x40;
  }
  else
  {
    keep = p->size - len - 0x40;
  }
  p->link = (PoolBlock *) ((u8 *) p + keep + 0x20);
  p->link->next = (PoolBlock *) ((u8 *) p->link + 0x20);
  p->link->prev = p;
  p->link->next->owner = p->link;
  p->link->next->link = old;
  old->prev = p->link->next;
  p->size = keep;
  p->link->next->size = len;
  if (high != 0)
  {
    p = p->link->next;
  }
  p->size = -p->size;
  p->link->unk10 = 0;
  return p;
}





