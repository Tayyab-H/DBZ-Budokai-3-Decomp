#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;
typedef struct FileHandle FileHandle;
typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;
typedef char FileRequestSize[(sizeof(FileRequest) == 0x64) ? 1 : -1];

typedef struct {
  FileRequest *graph;
  FileRequest *format;
  tcb_record *owner;
} Pending;



M2C_UNK collect_render_node_graph();
M2C_UNK destroy_sofdec_playback_slot();
void release_file_request(FileRequest *, s32);
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
M2C_UNK stop_sofdec_playback_slot();
extern Pending *D_00470998;

void FUN_0030f0e0(void)
{
  s32 *new_var3[2];
  Pending *p = D_00470998;
  s32 *s3;
  int new_var;
  if (p != 0)
  {
    s3 = *((s32 **) ((u8 *)p->owner + 0x30));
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
    retire_tcb_record(p->owner);
    if (p->graph != 0)
    {
      release_file_request(p->graph, 0);
    }
    if (p->format != 0)
    {
      release_file_request(p->format, 0);
    }
    release_pool_block(p);
    D_00470998 = 0;
  }
}
