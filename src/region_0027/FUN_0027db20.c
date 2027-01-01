#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef union {s128 packed;s16 ids[8];} SlotIds;
typedef struct {u8 pad[0x14];const RenderGraphSourceNode **pane;u8 pad18[4];const RenderGraphSourceNode **tracks;} ResourceList;
typedef struct {u8 pad[8];ResourceList *list;u8 *resource;} SelectResources;
typedef struct {u8 pad[0x10];f32 value;} Preview;
typedef struct {s8 stage,pane_state;u8 pad2[2];s8 character,costume;u8 pad6,side,pad8[2],state;s8 phase;u8 padC[0x20];void *visual,*fade,*transition;RenderRecordNode *node0,*node1,*node2;Preview *preview;RenderRecordNode *node3;u8 pad4C[4];RenderRecordNode *pane;f32 timer;} SelectState;
typedef void (*Step)(u8 *);
typedef struct {u8 pad[0x1C];Step step;u8 pad20[0x10];SelectState *owner;} SelectionTask;
extern SelectResources *D_00470810;
extern const SlotIds D_004532E0;
extern f32 D_004703BC,D_004E0614[];
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C,D_00470238;
extern void set_resource_translation_context(u8 *,s32);
extern void collect_render_node_graph(CollectRenderNode *,s32);
extern RenderRecordNode *acquire_render_record_node(const RenderGraphSourceNode *,f32);
extern RenderRecordNode *build_render_node_from_source(const RenderGraphSourceNode *,f32);
extern s32 FUN_00143f20(s32,s32,f32);
extern s32 FUN_00143d60(s32,s32,s32,s32 *);
extern void FUN_002b71c0(void *,s32,s32);
extern void FUN_00280dc0(void *);
extern void FUN_00282830(void *);
extern void FUN_002e3110(void *);
extern void FUN_0027b7e0(u8 *);
enum { PANE_OTHER_SIDE=2, PANE_ZERO_SIDE=3 };
void FUN_0027db20(SelectionTask *task)
{
    SelectState *state=task->owner;
    SelectResources *resources=D_00470810;
    RenderRecordNode **nodes[4] = {0};
    SlotIds slots;
    u8 *base;
    s32 translation;
    SelectResources *pane_resources;
    s32 i,pane;
    RenderRecordNode ***node;
    s16 *pair;
    nodes[0]=&state->node0;
    translation=0x3000;
    nodes[1]=&state->node1;
    nodes[2]=&state->node2;
    nodes[3]=&state->node3;
    slots=D_004532E0;
    base=resources->resource;
    D_00470704=base;
    D_0047070C=translation;
    D_00470708=0;
    set_resource_translation_context(base,translation);
    D_00470238=0;
    i=0;
    node=nodes;
    pair=slots.ids;
    do {
        RenderRecordNode *result;
        RenderRecordNode *old=**node;
        if(old!=0) collect_render_node_graph((CollectRenderNode *)old,1);
        result=acquire_render_record_node(resources->list->tracks[pair[state->side]],0.0f);
        ++i;
        pair+=2;
        **node=result;
        ++node;
    } while(i<4);
    { u8 side=(u8)state->side; pane=side ? PANE_OTHER_SIDE : PANE_ZERO_SIDE; }
    pane_resources=D_00470810;
    if(state->pane_state==1) {
        state->pane_state=2;
        base=pane_resources->resource;
        D_00470704=base;
        D_0047070C=translation;
        D_00470708=0;
        set_resource_translation_context(base,translation);
        D_00470238=0;
        if(state->pane) collect_render_node_graph((CollectRenderNode *)state->pane,1);
        state->pane=build_render_node_from_source(pane_resources->list->pane[pane],0.0f);
    }
    FUN_00143f20(1,0,D_004E0614[0]);
    if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(1,0,9,0);
    FUN_002b71c0(state->fade,state->character,state->costume);
    FUN_00280dc0(state->visual);
    switch(state->state) {
    case 0: case 1: case 6: case 7: break;
    case 2: case 3: case 4:
        if(state->transition) FUN_00282830(state->transition);
        break;
    case 5:
        if(state->transition) FUN_002e3110(state->transition);
        break;
    }
    state->timer=60.0f;
    state->preview->value=D_004703BC;
    state->stage=6;
    state->phase=3;
    task->step=FUN_0027b7e0==0?(Step)0:FUN_0027b7e0;
}
