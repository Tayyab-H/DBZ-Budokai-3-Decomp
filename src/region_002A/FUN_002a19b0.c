#include "m2c_prelude.h"
typedef struct Node Node;
typedef struct Request { char pad[4]; s16 status; char pad6[58]; Node *data; } Request;
struct Node { char pad[0x14]; Node *root; char pad18[8]; void *source20; void *source24; char pad28[0x28]; Node *resource; };
typedef void (*Callback)(void);
typedef struct State { char pad[0x44]; Request *req1; Request *req2; Node *node1; Node *node2; s32 render1; s32 render2; s32 zero; s32 duration; s32 pad64; s32 ready; char pad6c[0x88]; s32 value; } State;
typedef struct Object { char pad[0x1c]; Callback callback; } Object;
extern State *D_004708D0;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern void FUN_002a1980(void);
s32 build_render_node_from_source(void *, f32);
void release_file_request(Request *, s32);
void relocate_resource_graph(Node *);
void set_resource_translation_context(Node *, s32);
void FUN_002a19b0(Object *arg0) {
 State *state = D_004708D0;
 Request *first = state->req1;
 Request *second = state->req2;
 Callback callback;
 Node *context;
 if (first->status == 3 && second->status == 3) {
  state->req1 = (Request *)first->data;
  state->req2 = (Request *)second->data;
  state->node1 = first->data->resource;
  state->node2 = second->data->resource;
  if ((u32)state->node1->root <= (u32)state->node1)
   relocate_resource_graph(state->node1);
  first->data = 0;
  second->data = 0;
  release_file_request(first,0);
  release_file_request(second,0);
  context = state->node2;
  D_00470704 = (s32)context;
  D_0047070C = 0x860000;
  D_00470708 = 0;
  set_resource_translation_context(context,0x860000);
  D_00470238=0;
  state->render1=build_render_node_from_source(state->node1->root->source20,(f32)state->value);
  if (state->value >= 10000)
   state->render2=build_render_node_from_source(state->node1->root->source24,(f32)(state->value/10000));
  state->ready=1;
  state->zero=0;
  state->duration=0x41200000;
  callback = FUN_002a1980;
  if (callback == 0) callback = (Callback)0;
  else callback = FUN_002a1980;
  arg0->callback = callback;
 }
}
