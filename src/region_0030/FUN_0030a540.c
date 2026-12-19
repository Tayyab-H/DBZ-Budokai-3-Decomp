#include "m2c_prelude.h"

/* Shared scheduler and frame state, as in adjacent dialog callbacks. */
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
extern u8 *D_00470704;
extern u32 D_0047070C, D_00470708, D_00470238;
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);

void FUN_0030a540(tcb_record *task)
{
    RenderState *state=(RenderState *)task->rest[1];
    RenderRecordNode *nodes[1]={0};
    RenderRecordNode *active;
    u8 *header;
    s32 i;

    nodes[0]=state->node;
    header=state->header;
    D_00470704=header;
    D_0047070C=0x2000;
    D_00470708=0;
    set_resource_translation_context(header,0x2000);
    D_00470238=0;
    for (i=0;i<1;i++) {
        active=nodes[i];
        if (active) {
            advance_render_animation_node(active,1.0f);
            collect_render_queue_records((u8 *)active);
        }
    }
}
