#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_0030bd30(void *);
void FUN_0030c280(void *);
s32 build_render_node_from_source(s32,f32);
void dispatch_registered_resource_format(s32);
void release_file_request(void *,s32);
void relocate_resource_graph(s32);
void set_resource_translation_context(s32,s32);
extern s64 D_004701C0;
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern u8 *D_00470994;
extern f32 D_004E0614[];
extern void FUN_0030cd80();
typedef struct Req { u8 pad[4]; s16 status; u8 pad2[0x4E]; s32 data; } Req;
typedef struct Obj { s16 mode; s16 pad2; s16 active; u8 pad6[5]; s8 index; u8 padC[0xA]; s16 phase; u8 pad18[4]; f32 timer; u8 pad20[0x3C]; s32 node0,node1,node2; } Obj;
typedef struct Graph { u8 pad[0x14]; s32 *nodes; } Graph;
typedef struct State { Req *r0; Req *r1; Graph *graph; s32 resource; } State;
#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
void FUN_0030cf60(u8 *arg0)
{
    s16 ids[4];
    s32 callback;
    s32 context;
    State *state = (State *)D_00470994;
    Obj *obj = F(arg0,Obj *,0x30);
    if (state->resource == 0) {
        if (state->r1->status != 3) goto end;
        state->graph = (Graph *)state->r0->data;
        state->r0->data = 0;
        release_file_request(state->r0,0);
        state->r0 = 0;
        state->resource = state->r1->data;
        state->r1->data = 0;
        release_file_request(state->r1,0);
        state->r1 = 0;
        relocate_resource_graph((s32)state->graph);
        dispatch_registered_resource_format(state->resource);
    }
    FUN_00143f20(0,0,*D_004E0614);
    if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0,0,0x15,0);
    state = (State *)D_00470994;
    context = state->resource;
    D_00470704 = context;
    D_0047070C = 0x4000;
    D_00470708 = 0;
    set_resource_translation_context(context,0x4000);
    D_00470238 = 0;
    { typedef struct Pair { s64 a; } Pair;
      *(Pair *)ids = *(Pair *)&D_004701C0; }
    obj->node0 = build_render_node_from_source(state->graph->nodes[ids[obj->index]],0.0f);
    obj->node1 = build_render_node_from_source(state->graph->nodes[(ids+2)[obj->index]],0.0f);
    obj->node2 = build_render_node_from_source(state->graph->nodes[0],0.0f);
    FUN_0030c280(obj);
    FUN_0030bd30(obj);
    obj->phase = 4;
    obj->mode = 3;
    obj->active = 1;
    obj->timer = 30.0f;
    callback = (s32)(FUN_0030cd80 == 0 ? (void *)0 : (void *)FUN_0030cd80);
    F(arg0,s32,0x1C) = callback;
end:;
}
