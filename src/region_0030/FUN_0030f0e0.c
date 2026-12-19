#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK destroy_sofdec_playback_slot();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
M2C_UNK stop_sofdec_playback_slot();
extern s32 *D_00470998;

void FUN_0030f0e0(void)
{
  s32 *new_var3[2];
  s32 *p = D_00470998;
  s32 *s3;
  int new_var;
  if (p != 0)
  {
    s3 = *((s32 **) (p[2] + 0x30));
    new_var3[1] = (s32 *) s3[2];
    new_var3[0] = new_var3[1];
    if (new_var3[0] != 0)
    {
      if (new_var3[0][14] != 0)
      {
        collect_render_node_graph(new_var3[0][14], 1);
      }
      retire_tcb_record(new_var3[0]);
    }
    new_var3[0] = (s32 *) s3[3];
    if (new_var3[0] != 0)
    {
      s32 *q = new_var3[0] + 12;
      if ((*q) >= 0)
      {
        stop_sofdec_playback_slot(*q);
        destroy_sofdec_playback_slot(*q);
      }
      retire_tcb_record(new_var3[0]);
    }
    if (s3[4] != 0)
    {
      retire_tcb_record(s3[4]);
    }
    new_var = s3[1];
    if (new_var != 0)
    {
      release_pool_block(s3[1]);
    }
    if (s3[0] != 0)
    {
      release_pool_block(s3[0]);
    }
    release_pool_block(s3);
    retire_tcb_record(p[2]);
    if (p[0] != 0)
    {
      release_file_request(p[0], 0);
    }
    if (p[1] != 0)
    {
      release_file_request(p[1], 0);
    }
    release_pool_block(p);
    D_00470998 = 0;
  }
}

