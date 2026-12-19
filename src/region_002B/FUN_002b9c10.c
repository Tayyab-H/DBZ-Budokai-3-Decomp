#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 D_00470910;

void FUN_002b9c10(void)
{
  s32 cnt;
  s32 i;
  s32 val;

  i = 0;
  cnt = 0;
  do
  {
    val = *(s32 *)((u8 *)D_00470910 + i + 0x38);
    if (val)
    {
      retire_tcb_record(val);
      *(s32 *)((u8 *)D_00470910 + i + 0x38) = 0;
    }
    cnt++;
    i += 4;
  }
  while (cnt < 0x45);

  cnt = 0;
  i = 0;
  do
  {
    val = *(s32 *)((u8 *)D_00470910 + i);
    if (val)
    {
      release_file_request(val, 0);
      *(s32 *)((u8 *)D_00470910 + i) = 0;
    }
    val = *(s32 *)((u8 *)D_00470910 + i + 0x1c);
    if (val)
    {
      release_file_work_reference(val);
      *(s32 *)((u8 *)D_00470910 + i + 0x1c) = 0;
    }
    cnt++;
    i += 4;
  }
  while (cnt < 7);

  cnt = 0;
  i = 0;
  do
  {
    val = *(s32 *)((u8 *)D_00470910 + i + 0x168);
    if (val)
    {
      collect_render_node_graph(val, 1);
      *(s32 *)((u8 *)D_00470910 + i + 0x168) = 0;
    }
    cnt++;
    i += 4;
  }
  while (cnt < 0x3c);

  *(s32 *)((u8 *)D_00470910 + 0x27c) = 3;
}
