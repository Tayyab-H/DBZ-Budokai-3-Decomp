#include "m2c_prelude.h"

void FUN_002b5ef0();
void collect_render_node_graph(s32, s32);
void enqueue_render_graph_record(s32, s32);
void release_file_request(s32, s32);
void release_pool_block(void *);
void retire_tcb_record(void *);

typedef struct { s32 f0; s32 f4; void *f8; void *fC; s32 *f10; } Obj;
extern Obj *D_00470970;

void FUN_002f54c0(void)
{
  Obj *p = D_00470970;
  s32 *s3;
  s32 i;
  if (p != 0)
  {
    if (p != 0 && p->f10 != 0)
    {
      s3 = *(s32 **)((u8 *)p->f10 + 0x30);
      if (s3[0] != 0)
      {
        collect_render_node_graph(s3[0], 1);
        s3[0] = 0;
      }
      for (i = 0; i < 0x24; i++)
        enqueue_render_graph_record(s3[i + 1], 1);
      release_pool_block(s3);
      retire_tcb_record(p->f10);
      p->f10 = 0;
    }
    if (p->f0 != 0)
      release_file_request(p->f0, 0);
    if (p->f4 != 0)
      release_file_request(p->f4, 0);
    if (p->f8 != 0)
      release_pool_block(p->f8);
    if (p->fC != 0)
      release_pool_block(p->fC);
    release_pool_block(p);
    D_00470970 = 0;
    FUN_002b5ef0();
  }
}
