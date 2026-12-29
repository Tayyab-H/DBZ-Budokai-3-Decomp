#include "m2c_prelude.h"
typedef struct Tcb Tcb;
typedef void (*TcbCallback)(Tcb *);
struct Tcb {u8 pad00[0x1C];TcbCallback callback;};
typedef struct RenderNode RenderNode;
typedef struct LifecycleCommand {s8 slot;u8 mode;s16 resource,parameter,next;} LifecycleCommand;
typedef union CommandQuad {u128 alignment;LifecycleCommand entry[2];} CommandQuad;
typedef struct CommandList {LifecycleCommand entry[3];} CommandList;
extern const CommandQuad D_00455E10;
extern const CommandList D_00455E20;
extern s8 D_004B4B63[];
extern u8 D_00492FCE[],D_00492FD2[],D_00493032[];
extern u8 *D_00470910;
extern f32 D_004E0614[];
extern void FUN_002bba30(Tcb *);
extern void collect_render_node_graph(RenderNode *,s32);
extern void retire_tcb_record(Tcb *);
extern void FUN_0028ee90(void *,void *,void *,void *,const void *,s32,s32,s32);
extern void FUN_00143d60(s32,s32,s32,s32);
extern void FUN_00143f20(s32,s32,f32);
extern void FUN_002b5fd0(u64,u8);
#define NODE_AT(off) (*(RenderNode **)(D_00470910+(off)))
#define TASK_AT(off) (*(Tcb **)(D_00470910+(off)))
#define COUNT_AT(p,off) (*(s32 *)((p)+(off)))
static inline void discard_node(s32 offset) {
    RenderNode *node=NODE_AT(offset);
    if(node!=0) {collect_render_node_graph(node,1);NODE_AT(offset)=0;}
}
static inline void discard_task(s32 offset) {
    Tcb *task=TASK_AT(offset);
    if(task!=0) {retire_tcb_record(task);TASK_AT(offset)=0;}
}
static inline void load_commands(const void *command) {
    u8 *state=D_00470910;
    FUN_0028ee90(state+0x38,state+0x14C,state+0x158,state+0x168,command,COUNT_AT(state,0x274),COUNT_AT(state,0x278),0x600000);
}
void FUN_002bbcb0(Tcb *task) {
    CommandQuad first=D_00455E10;
    CommandList second=D_00455E20;
    const u8 *buttons=D_00492FCE;
    const u8 *horizontal=D_00492FD2;
    const u8 *vertical=D_00493032;
    u8 *state=D_00470910;
    s32 *window_field;
    s32 window;
    s32 player=D_004B4B63[0];
    s32 pad_offset=player*0xB8;
    u16 flags=*(u16 *)(buttons+pad_offset);
    s32 movement=*(u16 *)(horizontal+pad_offset)|*(u16 *)(vertical+pad_offset);
    TcbCallback callback;
    window_field=(s32 *)(state+0x40C);
    window=*window_field;
    if((flags&1)!=0U) {
        FUN_002b5fd0(0x0004004000040000ULL,(u8)(1u<<player));
        return;
    }
    if(flags&0x1000) {
        window=1;
        *window_field=window;
        goto close;
    }
    if(flags&0x4000) {
close:
        discard_node(0x1C4);discard_task(0xAC);
        if(window==0) {discard_node(0x1D0);discard_task(0xBC);}
        else second.entry[1].slot=-1;
        load_commands(&second);
        if(COUNT_AT(D_00470910,0x40C)==0) {
            FUN_00143f20(0,0,D_004E0614[0]);
            if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,3,0);
        } else {
            FUN_00143f20(0,0,D_004E0614[0]);
            if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,5,0);
        }
        callback=FUN_002bba30;
        task->callback=callback==0 ? 0:callback;
        return;
    }
    switch(movement & 0x50) {case 0x10:case 0x40:break;default:return;}
    FUN_00143f20(0,0,D_004E0614[0]);
    if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,2,0);
    window^=1;
    COUNT_AT(D_00470910,0x40C)=window;
    first.entry[0].parameter=window+0x5E;
    load_commands(&first);
}

