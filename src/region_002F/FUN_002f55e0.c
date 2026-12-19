#include "m2c_prelude.h"

void collect_render_node_graph(s32, s32);
void enqueue_render_graph_record(s32, s32);
void release_pool_block(void *);
void retire_tcb_record(s32);

typedef struct { s32 a; s32 b[0x24]; } Graph;
typedef struct { u8 pad[0x30]; Graph *g; } Inner;
typedef struct { u8 pad[0x10]; Inner *in; } Outer;
extern Outer *D_00470970;

void FUN_002f55e0(void)
{
  Outer *o = D_00470970;
  Inner *in;
  Graph *g;
  s32 *p;
  s32 i;
  if (o == 0) return;
  in = o->in;
  if (in == 0) return;
  g = in->g;
  if (g->a != 0) {
    collect_render_node_graph(g->a, 1);
    g->a = 0;
  }
  for (i = 0; i < 0x24; i++) {
    enqueue_render_graph_record(g->b[i], 1);
  }
  release_pool_block(g);
  retire_tcb_record((s32)o->in);
  o->in = 0;
}
