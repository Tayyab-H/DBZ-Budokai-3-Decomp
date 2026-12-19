#include "dialog_tcb.h"
#include "dialog_tables.h"
/* Frame callback layout follows the accepted register_tcb interface.
 * Pinned retail constructor evidence is in the companion receipt. */
typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16]; u32 match_mask,match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous,*next; u32 rest[5]; char payload[1];
};
typedef struct AnimationContext {
    u8 pad[0x10];
    void *secondary;
} AnimationContext;
typedef struct {
    AnimationContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
} RenderRecordNode;
typedef struct {
    void *source;
    u8 *header;
    u8 *dialog_left, *dialog_right, *transition_left, *transition_right;
    u8 reserved_18, transition_left_active, transition_right_active, reserved_1b;
    RenderRecordNode *node; f32 opacity,remaining;
} RenderState;
extern u8 *D_00470704;
extern u32 D_0047070C,D_00470708,D_00470238;
extern s16 FUN_0030d160(void *);
extern void FUN_0030d240(void *);
extern s8 FUN_0027dab0(void *);
extern void FUN_0027e120(u8 *);
/* Both callers pass 255; the transition task stores its low byte. */
extern u8 *FUN_0030d480(u8,u8,u8);
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_0030a120(tcb_record *);
void FUN_00309fa0(tcb_record *task) {
    RenderState *state=(RenderState *)task->rest[1];
    RenderRecordNode *nodes[1]={0};
    s32 i;
    u8 *header;
    nodes[0]=state->node;
    header=state->header;
    D_00470704=header; D_0047070C=0x2000; D_00470708=0;
    set_resource_translation_context(header,0x2000);
    D_00470238=0;
    for(i=0;i<1;i++) {
        RenderRecordNode *node=nodes[i];
        if(node) { advance_render_animation_node(node,1.0f); collect_render_queue_records((u8 *)node); }
    }
    if (state->transition_right_active) {
        if (FUN_0030d160(state->transition_right)!=7) return;
        FUN_0030d240(state->transition_right);
        state->transition_right=0;
        state->dialog_right=FUN_0027e2d0(5,7,0,-1,DIALOG_SELECTION_BYTE(D_005C4126, 1),DIALOG_SELECTION_BYTE(D_005C412A, 1),0,3);
        state->transition_right_active=0;
    } else {
        if (FUN_0027dab0(state->dialog_right)<7) return;
        FUN_0027e120(state->dialog_right);
        state->dialog_right=0;
        state->transition_right=FUN_0030d480(5,1,0xff);
        state->transition_right_active=1;
    }
    D_005C4122[1]=state->transition_right_active;
    task->frame_callback=FUN_0030a120==0 ? 0 : FUN_0030a120;
}
