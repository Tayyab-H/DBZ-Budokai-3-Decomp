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
void FUN_0030a120(tcb_record *task) {
    RenderState *state=(RenderState *)task->rest[1];
    RenderRecordNode *nodes[1]={0};
    s32 i;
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
    if(state->transition_active[1]) {
        if(FUN_0030d160(state->transition[1])<4) return;
    } else {
        if(FUN_0027dab0(state->dialog[1])<4) return;
        D_005C4126[1]=FUN_0027dae0(state->dialog[1]);
        D_005C412A[1]=FUN_0027dad0(state->dialog[1]);
    }
    input=D_00492FCE[0]|D_00493086[0];
    if(input&0x1000) {
        s32 can_advance=0;
        if(state->transition_active[1]) {
            FUN_0030d290((Obj_0030D140_a0 *)state->transition[1]);
            can_advance=1;
        } else {
            DialogPrefix *work;
            if(FUN_0027dab0(state->dialog[1])==5) return;
            work=(DialogPrefix *)state->dialog[1]->rest[1];
            work->flags|=8;
            can_advance=1;
        }
        if(can_advance) {
            if(state->transition_active[0]) FUN_0030d170(state->transition[0],4);
            else FUN_0027dac0(state->dialog[0],4);
            NEXT(task,FUN_0030a5e0);
        }
        return;
    }
    {
        if(input&0x300) {
            if(state->transition_active[1]) FUN_0030d300(state->transition[1]);
            else FUN_0027db20(state->dialog[1]);
            NEXT(task,FUN_00309fa0);
        }
        if(state->transition_active[1]) {
            if(FUN_0030d140(state->transition[1])!=1) return;
        } else {
            if(FUN_0027daa0(state->dialog[1])!=1) return;
        }
        FUN_002e6b50();
        NEXT(task,FUN_00309e40);
    }
}
