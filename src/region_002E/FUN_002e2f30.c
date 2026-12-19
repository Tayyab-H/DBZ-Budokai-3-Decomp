#include "m2c_prelude.h"
void FUN_00143f20(s32,s32,f32);
void FUN_00143d60(s32,s32,s32,s32);
s32 acquire_render_record_node(s32,f32);
void release_file_request(void *,s32);
void relocate_resource_graph(s32);
void dispatch_registered_resource_format(s32);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern u8 *D_00470940;
extern f32 D_004E0614[];
extern void FUN_002e2e50();
typedef struct Ids { s32 a[2]; f32 b; } Ids;
extern Ids D_00456D88;
#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
typedef struct Graph { u8 pad[0x1c]; s32 *nodes; } Graph;
typedef struct Request { u8 pad[4]; s16 status; u8 pad2[0x4e]; s32 data; } Request;
typedef struct State { Request *r0,*r1; Graph *graph; s32 resource; } State;
typedef struct Obj { u8 pad[2]; s8 index; u8 pad1; s8 active; u8 pad2[3]; f32 timer; u8 pad3[4]; s32 node0,node1,node2; } Obj;
void FUN_002e2f30(u8 *arg0)
{
  s16 ids[6];
  s32 index;
  s32 callback;
  Ids *new_var;
  s32 context;
  State *state = (State *) D_00470940;
  Obj *obj = *((Obj **) (((u8 *) arg0) + 0x30));
  if (state->resource == 0)
  {
    if (state->r1->status != 3)
    {
      goto end;
    }
    state->graph = (Graph *) state->r0->data;
    state->r0->data = 0;
    release_file_request(state->r0, 0);
    state->r0 = 0;
    state->resource = state->r1->data;
    state->r1->data = 0;
    release_file_request(state->r1, 0);
    state->r1 = 0;
    relocate_resource_graph((s32) state->graph);
    dispatch_registered_resource_format(state->resource);
  }
  FUN_00143f20(0, 0, *D_004E0614);
  if (!((*D_004E0614) <= 0.0f))
  {
    FUN_00143d60(0, 0, 0x15, 0);
  }
  state = (State *) D_00470940;
  context = state->resource;
  D_00470704 = context;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x6000);
  new_var = &D_00456D88;
  D_00470238 = 0;
  {
    typedef struct Pair
    {
      s64 a;
    } Pair;
    const volatile Ids *src = new_var;
    Ids *dst = (Ids *) ids;
    { s64 first = *((const volatile s64 *)src); f32 last = src->b; *((s64 *)dst) = first; dst->b = last; }
  }
  index = obj->index;
  obj->node0 = acquire_render_record_node(state->graph->nodes[ids[index]], 0.0f);
  obj->node1 = acquire_render_record_node(state->graph->nodes[(ids + 2)[index]], 0.0f);
  obj->node2 = acquire_render_record_node(state->graph->nodes[(ids + 4)[index]], 0.0f);
  obj->active = 1;
  obj->timer = 30.0f;
  callback = (s32) ((FUN_002e2e50 == 0) ? ((void *) 0) : ((void *) FUN_002e2e50));
  *((s32 *) (((u8 *) arg0) + 0x1C)) = callback;
  end:
  ;

  ;
}

