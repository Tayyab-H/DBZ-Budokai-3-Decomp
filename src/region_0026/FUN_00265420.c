#include "m2c_prelude.h"
typedef struct RenderState { f32 unknown0; f32 value; u8 rest[0x48]; } RenderState;
typedef struct Source { u8 pad[8]; s32 first; s32 second; } Source;
typedef struct Parent { u8 pad[0x14]; Source *source; } Parent;
typedef struct Object {
    Parent *parent;
    s32 context;
    u8 pad8[0xC];
    s32 node;
    u8 pad18[0x18];
    u8 level;
    u8 pad31;
    u16 flags;
    u8 pad34[0x10];
    f32 value;
    f32 timer;
} Object;
void advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
void collect_render_node_graph(s32, s32);
void collect_render_queue_records(s32);
void load_default_render_state_record(RenderState *);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_resource_translation_context(s32, s32);
void update_render_state_record(RenderState *);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
void FUN_00265420(Object *obj)
{
    RenderState state;
    f32 current;
    f32 value;
    s32 node;
    s32 context;
    node = obj->node;
    value = 0.0f;
    context = obj->context;
    D_00470704 = context;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x1000);
    D_00470238 = 0;
    if (!(obj->flags & 4)) {
        if (node == 0) {
            obj->timer = 160.0f;
            obj->node = build_render_node_from_source(obj->parent->source->first, value);
            node = obj->node;
        } else {
            current = obj->timer - D_004703BC;
            obj->timer = current;
            if (current < 0.0f) {
                collect_render_node_graph(node, 1);
                obj->node = build_render_node_from_source(obj->parent->source->second, value);
                obj->flags |= 4;
                node = obj->node;
            }
        }
    } else {
        value = obj->value;
        current = (f32)(obj->level * 50);
        if (current < value) {
            value -= 1.5f;
            if (!(current <= value)) {
                value = current;
            }
        } else if (!(current <= value)) {
            value += 1.5f;
            if (current < value) {
                value = current;
            }
        }
    }
    if (obj->flags & 4) {
        load_default_render_state_record(&state);
        obj->value = value;
        state.value = value;
        push_render_state_record(0);
        update_render_state_record(&state);
    }
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
    if (obj->flags & 4) {
        pop_render_state_record();
    }
}
