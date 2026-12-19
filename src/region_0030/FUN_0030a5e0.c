#include "m2c_prelude.h"
#include "dialog_tables.h"
/* Scheduler ABI from register_tcb and the 0x28-byte state constructor.
 * The numeric callback addresses in this family come from the frame dispatcher. */
typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16]; u32 match_mask,match_value; volatile u32 priority;
    void (*frame_callback)(tcb_record *); void (*retire_callback)(tcb_record *);
    tcb_record *previous,*next; u32 rest[5]; char payload[1];
};
typedef struct AnimationContext { u8 pad[0x10]; void *secondary; } AnimationContext;
typedef struct { AnimationContext *context; u32 flags; s32 mask; u32 modes; f32 frame; } RenderRecordNode;
typedef struct {
    u8 *source, *header;
    tcb_record *dialog[2];
    u8 *transition[2];
    u8 reserved_18, transition_active[2], reserved_1b;
    RenderRecordNode *node;
    f32 opacity, remaining;
} RenderState;
typedef struct { u8 reserved[6]; u8 flags; } DialogPrefix;
typedef struct Obj_0030D140_a0 Obj_0030D140_a0;
extern u8 *D_00470704;
extern u32 D_0047070C, D_00470708, D_00470238;
extern u16 D_00492FCE[], D_00493086[];
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(u8 *);
extern s16 FUN_0030d140(void *),FUN_0030d160(void *);
extern s8 FUN_0027daa0(void *),FUN_0027dab0(void *);
/* Both getters load signed bytes; published declarations return s16. */
extern s16 FUN_0027dae0(void *),FUN_0027dad0(void *);
extern void FUN_0030d170(void *,s16),FUN_0027dac0(void *,s8);
extern void FUN_0030d300(u8 *),FUN_0030d290(Obj_0030D140_a0 *);
extern void FUN_0027db20(void *),FUN_002e6b50(void);
extern void FUN_00309fa0(tcb_record *),FUN_0030a120(tcb_record *),FUN_0030a3c0(tcb_record *);
extern void FUN_0030a5e0(tcb_record *),FUN_00309e40(tcb_record *),FUN_0030a540(tcb_record *);
#define NEXT(task,fn) ((task)->frame_callback=(fn)==0?0:(fn))
/* Assembly-backed controller records: 0xD680 bytes each, with the
 * aligned 64-bit action mask at +0x90. */
typedef struct {
    u8 prefix[0x90];
    s64 bits;
    u8 suffix[0xD680 - 0x98];
} ActionEntry;
typedef char ActionEntryStride[sizeof(ActionEntry) == 0xD680 ? 1 : -1];
extern u8 D_0058F680[];
/* Accepted FUN_0027fae0 observes exactly two controller status words. */
extern s32 D_00470838[2];
extern s64 D_004B4B48[];
extern void FUN_0027d330(void *,s64), FUN_001f0830(s32,s32), FUN_001f0810(s32,s32);
void FUN_0030a5e0(tcb_record *task) {
    RenderState *state=(RenderState *)task->rest[1];
    RenderRecordNode *nodes[1]={0};
    s32 i, mask_side, cancel_side;
    u8 *mask_row, *cancel_row;
    u8 *header;
    u32 input;
    nodes[0]=state->node;
    header=state->header;
    D_00470704=header; D_0047070C=0x2000; D_00470708=0;
    set_resource_translation_context(header,0x2000);
    D_00470238=0;
    for(i=0;i<1;i++) {
        RenderRecordNode *node=nodes[i];
        if(node) { advance_render_animation_node(node,1.0f); collect_render_queue_records((u8 *)node); }
    }
    for(i=0;i<2;i++)
        if((D_00470838[i]&0x7fff)==4) D_004B4B48[0]|=((ActionEntry *)D_0058F680)[i].bits;
    /* Keep the side number and the parallel, pointer-sized row cursor separate.
     * The two handles for each side are stored in parallel arrays at +8/+16. */
    for(mask_side=0,mask_row=(u8 *)state; mask_side<2; ++mask_side,mask_row+=sizeof(tcb_record *)) {
        tcb_record *dialog=*(tcb_record **)(mask_row+0x08);
        FUN_0027d330(dialog,D_004B4B48[0]);
    }
    if(state->transition_active[0]) {
        if(FUN_0030d160(state->transition[0])<4) return;
    } else {
        if(FUN_0027dab0(state->dialog[0])<4) return;
        D_005C4126[0]=FUN_0027dae0(state->dialog[0]);
        D_005C412A[0]=FUN_0027dad0(state->dialog[0]);
    }
    input=D_00492FCE[0]|D_00493086[0];
    if(input&0x1000) {
        if(!state->transition_active[0] && FUN_0027dab0(state->dialog[0])==5) return;
        for(cancel_side=0,cancel_row=(u8 *)state; cancel_side<2; ++cancel_side,cancel_row+=sizeof(tcb_record *)) {
            if(state->transition_active[cancel_side])
                FUN_0030d300(*(u8 **)(cancel_row+0x10));
            else
                FUN_0027db20(*(tcb_record **)(cancel_row+0x08));
        }
        FUN_001f0830(0x17,2); FUN_001f0810(10,0);
        NEXT(task,FUN_0030a540);
    } else if(input&0x300) {
        if(state->transition_active[0]) FUN_0030d300(state->transition[0]);
        else FUN_0027db20(state->dialog[0]);
        NEXT(task,FUN_0030a3c0);
    } else {
        if(state->transition_active[0]) {
            if(FUN_0030d140(state->transition[0])!=1) return;
        } else if(FUN_0027daa0(state->dialog[0])!=1) return;
        if(!state->transition_active[1]) {
            DialogPrefix *work=(DialogPrefix *)state->dialog[1]->rest[1];
            if(work->flags&8) {
                work->flags&=(u8)~8;
                FUN_0027dac0(state->dialog[1],4);
            }
        } else FUN_0030d170(state->transition[1],4);
        NEXT(task,FUN_0030a120);
    }
}
