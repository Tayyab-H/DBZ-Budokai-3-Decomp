#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 D_004708B4;

void FUN_0029a8f0(void)
{
  s32 i;
  s32 off;
  s32 val;

  i = 0;
  off = 0;
  do {
    val = *(s32 *)((u8 *)D_004708B4 + off + 0x20);
    if (val != 0) {
      retire_tcb_record(val);
    }
    i++;
    off += 4;
  } while (i < 0xE);

  off = 0;
  i = 0;
  do {
    val = *(s32 *)((u8 *)D_004708B4 + i);
    if (val != 0) {
      release_file_request(val, 0);
    }
    val = *(s32 *)((u8 *)D_004708B4 + i + 0x10);
    if (val != 0) {
      release_file_work_reference(val);
    }
    off++;
    i += 4;
  } while (off < 4);

  off = 0;
  i = 0;
  do {
    val = *(s32 *)((u8 *)D_004708B4 + i + 0x68);
    if (val != 0) {
      collect_render_node_graph(val, 1);
    }
    off++;
    i += 4;
  } while (off < 0x4D);

  release_pool_block(D_004708B4);
  D_004708B4 = 0;
}







