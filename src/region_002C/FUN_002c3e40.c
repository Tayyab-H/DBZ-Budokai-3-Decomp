#include "m2c_prelude.h"
void collect_render_node_graph(s32, s32);
void FUN_002c0750(void *);
void FUN_002c04b0(s32);
void FUN_0027e120(s32);
void FUN_0027e070(void);
void FUN_0028df20(void);
void FUN_002b5ef0(void);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern u8 *D_00470914;

void FUN_002c3e40(void)
{
  u8 *record = D_00470914;
  u8 *task = *((u8 **) (record + 8));
  u8 **slot = (u8 **) (task + 0x30);
  if ((*((u8 **) (record + 8))) != 0)
  {
    u8 *context = *slot;
    if ((*((s32 *) (context + 8))) != 0)
    {
      collect_render_node_graph(*((s32 *) (context + 8)), 1);
      *((s32 *) (context + 8)) = 0;
    }
    {
      s32 *nodes[12] = {0};
      s32 i;
      nodes[0] = (s32 *) (context + 0xC);
      nodes[1] = (s32 *) (context + 0x10);
      nodes[2] = (s32 *) (context + 0x14);
      nodes[3] = (s32 *) (context + 0x18);
      nodes[4] = (s32 *) (context + 0x1C);
      nodes[5] = (s32 *) (context + 0x20);
      nodes[6] = (s32 *) (context + 0x24);
      nodes[7] = (s32 *) (context + 0x28);
      nodes[8] = (s32 *) (context + 0x2C);
      nodes[9] = (s32 *) (context + 0x34);
      nodes[10] = (s32 *) (context + 0x38);
      nodes[11] = (s32 *) (context + 0x30);
      for (i = 0; i < 12; ++i)
      {
        if ((*nodes[i]) != 0)
        {
          collect_render_node_graph(*nodes[i], 1);
        }
        *nodes[i] = 0;
      }

    }
    FUN_002c0750(context);
    FUN_002c04b0(*((s32 *) (context + 0x9C)));
    if ((*((s32 *) (context + 0xA0))) != 0)
    {
      FUN_0027e120(*((s32 *) (context + 0xA0)));
      FUN_0027e070();
    }
    if ((*((s32 *) (context + 0xA4))) != 0)
    {
      retire_tcb_record(*((s32 *) (context + 0xA4)));
    }
    release_pool_block(context);
    retire_tcb_record(*((s32 *) (record + 8)));
    if ((*((void **) (context + 0))) != 0)
    {
      release_pool_block(*((void **) (context + 0)));
    }
    if ((*((void **) (context + 4))) != 0)
    {
      release_pool_block(*((void **) (context + 4)));
    }
  }
  release_pool_block(record);
  D_00470914 = 0;
  FUN_002b5ef0();
  FUN_0028df20();
  FUN_0027e070();
}

