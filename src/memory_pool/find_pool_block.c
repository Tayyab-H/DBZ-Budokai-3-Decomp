#include "m2c_prelude.h"

typedef struct Blk {
  s32 size;
  s32 pad4;
  struct Blk *next8;
  struct Blk *nextC;
  s32 pad10;
  struct Blk *link14;
  struct Blk *link18;
} Blk;

extern Blk *D_004702B8;
extern Blk *D_004702BC;

Blk *find_pool_block(s32 arg0, s32 arg1)
{
  Blk *p;
  if (arg1 == 0) {
    for (p = D_004702B8; p != 0; p = p->link18->nextC) {
      if (p->size >= arg0) return p;
    }
  } else {
    for (p = D_004702BC->next8; p != 0; p = ((volatile Blk *)p)->link14->next8) {
      if (p->size >= arg0) return p;
      if (!p->link14) break;
    }
  }
  return 0;
}
