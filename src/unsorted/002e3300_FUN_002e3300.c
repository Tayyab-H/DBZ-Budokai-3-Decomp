#include "m2c_prelude.h"

void FUN_002b5210(void);
void collect_render_node_graph(void *, s32);
void release_pool_block(u8 *);
typedef struct TaskRecord TaskRecord;
void retire_tcb_record(TaskRecord *);

void FUN_002e3300(void *arg0)
{
  u8 *obj = *(u8 **)((u8 *)arg0 + 0x30);
  void *buf[4] = {0};
  s32 i;
  void **q;
  i = 0;
  buf[i] = *((void **) (obj + 0x10));
  buf[1] = *((void **) (obj + 0x14));
  buf[2] = *((void **) (obj + 0x18));
  buf[3] = *((void **) (obj + 0x1C));
  q = buf;
  for (; i < 4; i++, q++)
  {
    if ((*q) != 0)
    {
      collect_render_node_graph(*q, 1);
    }
  }

  release_pool_block(obj);
  retire_tcb_record(arg0);
  FUN_002b5210();
}
