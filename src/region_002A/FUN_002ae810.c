#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK memset_001258f8();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();

typedef struct {
  u8 pad0[0x10];
  s32 n10;
  u8 pad14[4];
  s32 n18;
} Info;

typedef struct {
  s32 f0;
  s32 f4;
  void *f8;
  Info *fC;
  u8 pad10[0x10];
  s32 *f20;
  s32 *f24;
} Obj;

void FUN_002ae810(Obj *o)
{
  s32 i;
  s32 j;

  if (o->fC != 0)
  {
    for (i = 0; i < o->fC->n10; i++)
      collect_render_node_graph(o->f20[i], 1);
    for (j = 0; j < o->fC->n18; j++)
      collect_render_node_graph(o->f24[j], 1);
    if (o->f4 != 0)
    {
      release_file_work_reference(o->f4);
      o->f4 = 0;
    }
    if (o->f20 != 0)
    {
      release_pool_block(o->f20);
      o->f20 = 0;
    }
    if (o->f24 != 0)
    {
      release_pool_block(o->f24);
      o->f24 = 0;
    }
    memset_001258f8(o->fC, 0, 0x30);
  }
  if (o->f8 != 0)
  {
    if (o->f0 != 0)
    {
      release_file_work_reference(o->f0);
      o->f0 = 0;
    }
    memset_001258f8(o->f8, 0, 0x20);
  }
}

extern void unused_old(u8 *arg0);









