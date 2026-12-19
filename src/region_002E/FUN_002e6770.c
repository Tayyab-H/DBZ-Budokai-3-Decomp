#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK FUN_002c04b0();
M2C_UNK FUN_002f2500();
M2C_UNK collect_render_node_graph();
M2C_UNK destroy_sofdec_playback_slot();
M2C_UNK enqueue_render_graph_record();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *D_00470948;

void FUN_002e6770(void)
{
  s32 temp_a0;
  s32 temp_a0_11;
  s32 temp_a0_2;
  u8 **new_var3;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 *new_var2;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a0_8;
  s8 *new_var4;
  s32 var_s3;
  u8 *temp_a0_10;
  u8 *temp_a0_12;
  u8 *temp_a0_13;
  s8 *new_var;
  s8 *new_var5;
  u8 *temp_a0_9;
  u8 *temp_s0;
  s8 *temp_s1;
  u8 *temp_s2;
  u8 *temp_v0;
  u8 *temp_v0_2;
  u8 *var_s2;
  temp_s1 = D_00470948;
  temp_v0 = *((u8 **) (((s8 *) temp_s1) + 8));
  new_var3 = &(*((u8 **) (((s8 *) temp_v0) + 0x30)));
  new_var = (s8 *) temp_s1;
  if (temp_v0 != ((void *) 0))
  {
    temp_s0 = *new_var3;
    FUN_002c04b0(*((s32 *) (((s8 *) temp_s0) + 8)));
    temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x10));
    if (temp_a0 != 0)
    {
      collect_render_node_graph(temp_a0, 1);
    }
    temp_a0_2 = *((s32 *) (((s8 *) temp_s0) + 0x18));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    temp_a0_3 = *((s32 *) (((s8 *) temp_s0) + 0x14));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
    }
    temp_a0_4 = *((s32 *) (((s8 *) temp_s0) + 0x1C));
    if (temp_a0_4 != 0)
    {
      collect_render_node_graph(temp_a0_4, 1);
    }
    temp_a0_5 = *((s32 *) (((s8 *) temp_s0) + 0x20));
    if (temp_a0_5 != 0)
    {
      collect_render_node_graph(temp_a0_5, 1);
    }
    new_var5 = (s8 *) temp_s0;
    temp_a0_6 = *((s32 *) (new_var5 + 0x24));
    if (temp_a0_6 != 0)
    {
      collect_render_node_graph(temp_a0_6, 1);
    }
    var_s3 = 0;
    var_s2 = temp_s0;
    do
    {
      temp_a0_7 = *((s32 *) (((s8 *) var_s2) + 0x30));
      new_var2 = (s32 *) (((s8 *) var_s2) + 0x30);
      if (temp_a0_7 != 0)
      {
        collect_render_node_graph(temp_a0_7, 1);
        *new_var2 = 0;
      }
      var_s3 += 1;
      var_s2 += 0xC;
    }
    while (var_s3 < 0xD);
    temp_a0_8 = *((s32 *) (new_var5 + 0x28));
    if (temp_a0_8 != 0)
    {
      enqueue_render_graph_record(temp_a0_8, 1);
      *((s32 *) ((new_var4 = new_var5) + 0x28)) = 0;
    }
    temp_a0_9 = *((u8 **) (new_var5 + 0));
    if (temp_a0_9 != ((void *) 0))
    {
      release_pool_block(temp_a0_9);
    }
    temp_a0_10 = *((u8 **) (new_var5 + 4));
    if (temp_a0_10 != ((void *) 0))
    {
      release_pool_block(temp_a0_10);
    }
    temp_v0_2 = *((u8 **) (new_var5 + 0x114));
    if (temp_v0_2 != ((void *) 0))
    {
      temp_a0_11 = *((s32 *) (((s8 *) temp_v0_2) + 0x30));
      temp_s2 = temp_v0_2 + 0x30;
      if (temp_a0_11 >= 0)
      {
        destroy_sofdec_playback_slot(temp_a0_11);
      }
      *((s32 *) (((s8 *) temp_v0_2) + 0x30)) = -1;
      *((s16 *) (((s8 *) temp_s2) + 4)) = -1;
      *((s16 *) (((s8 *) temp_s2) + 6)) = -1;
      retire_tcb_record(*((u8 **) (new_var5 + 0x114)));
    }
    release_pool_block(temp_s0);
    retire_tcb_record(*((u8 **) (new_var + 8)));
  }
  temp_a0_12 = *((u8 **) (new_var + 0xC));
  if (temp_a0_12 != ((void *) 0))
  {
    retire_tcb_record(temp_a0_12);
  }
  temp_a0_13 = *((u8 **) (new_var + 0x10));
  if (temp_a0_13 != ((void *) 0))
  {
    retire_tcb_record(temp_a0_13);
  }
  release_pool_block(D_00470948);
  D_00470948 = (void *) 0;
  FUN_002b5ef0();
  FUN_002f2500();
}

