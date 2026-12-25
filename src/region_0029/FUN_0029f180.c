#include "common.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderStateRecord RenderStateRecord;
typedef union { u128 quad; f32 lane[4]; } Vector;
typedef struct {
    s32 selector0, selector4;
    u8 unknown08[0x10];
    s32 mode;
    RenderRecordNode *node;
} Selection;
typedef struct {
    Vector position;
    RenderRecordNode *node;
    u32 unknown14;
    u8 *resource;
    s32 offset;
    s32 translation;
} NodeData;
typedef struct {
    u8 unknown00[0x20];
    s32 index, stride, count;
    u8 unknown2c[0x14];
    u32 input_mask;
} SelectionState;
extern SelectionState *D_004708CC;
typedef struct { u8 padding[0x23]; s8 flags; } Input;
extern Input D_004B4B40[];
extern s32 D_00470238,D_00470708,D_0047070C;
extern u8 *D_00470704;
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void apply_render_position_vector(const f32 *);
extern void collect_render_queue_records(u8 *);
extern void pop_render_state_record(void);
extern void push_render_state_record(const RenderStateRecord *);
extern void set_resource_translation_context(u8 *,s32);
void FUN_0029f180(Selection *arg0, NodeData *arg1)
{
    Vector position;
    s32 mode;
    u8 *resource1, *resource2;
    u32 mask;
    s32 stride;
    s32 product;
    s32 offset1, offset2;
    s32 index, count, input, translation1, translation2;
    SelectionState *state;
    mode = arg0->mode;
    state = D_004708CC;
    switch (mode) {
    case 0:
        break;
    case 1:
    case 2:
    default:
        {
            const Input *menu;
            SelectionState *current = D_004708CC;
            u8 *dest;
            menu = D_004B4B40;
            input = menu->flags;
            index = current->index;
            dest = (u8 *)&position;
            stride = current->stride; count = current->count;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(arg1)
                sqc2 vf1, 0(dest)
            }
        }
        position.lane[1] += (f32)(stride * index);
        if (arg0->selector4 >= 0) {
            push_render_state_record(0);
            apply_render_position_vector(position.lane);
            translation1 = arg1->translation;
            offset1 = arg1->offset;
            resource1 = arg1->resource;
            D_00470704 = resource1;
            D_0047070C = offset1;
            D_00470708 = translation1;
            set_resource_translation_context(resource1,offset1);
            D_00470238 = translation1;
            advance_render_animation_node(arg1->node,1.0f);
            pop_render_state_record();
            collect_render_queue_records((u8 *)arg1->node);
        }
        if (arg0->selector0 >= 0) {
            push_render_state_record(0);
            apply_render_position_vector(position.lane);
            translation2 = arg1->translation;
            offset2 = arg1->offset;
            resource2 = arg1->resource;
            D_00470704 = resource2;
            D_0047070C = offset2;
            D_00470708 = translation2;
            set_resource_translation_context(resource2,offset2);
            D_00470238 = translation2;
            advance_render_animation_node(arg0->node,1.0f);
            pop_render_state_record();
            collect_render_queue_records((u8 *)arg0->node);
            mask = state->input_mask;
            if ((input & 0x10) & mask) {
                index -= 1;
                if (index < 0)
                    index = count - 1;
            } else if ((input & 0x40) & mask) {
                index += 1;
                if (index >= count)
                    index = 0;
            }
            D_004708CC->index = index;
        }
        break;
    }
}