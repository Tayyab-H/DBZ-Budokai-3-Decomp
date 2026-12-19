#include "m2c_prelude.h"

void advance_render_animation_node(s32, f32);
void apply_scene_effect_track_state(void *);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
void begin_fade_increment_and_set_ready(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern f32 D_004703BC;

void tick_scene_effect_render_context(u8 *task)
{
    u8 *ctx;
    s32 node;
    s32 i;
    s32 *ptr;
    s32 resource;
    f32 time;
    ctx = *(u8 **)(task + 0x30);
    resource = *(s32 *)(ctx + 4);
    D_00470704 = resource;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00470238 = 0;
    {
        s32 nodes[6] = {0};
        nodes[0] = *(s32 *)(ctx + 8);
        nodes[1] = *(s32 *)(ctx + 0xC);
        nodes[2] = *(s32 *)(ctx + 0x10);
        nodes[3] = *(s32 *)(ctx + 0x14);
        nodes[4] = *(s32 *)(ctx + 0x24);
        nodes[5] = *(s32 *)(ctx + 0x2C);
        resource = *(s32 *)(ctx + 4);
        D_00470704 = resource;
        D_0047070C = 0x1000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x1000);
        D_00470238 = 0;
        i = 0;
        ptr = nodes;
        do {
            node = *ptr;
            if (node != 0) {
                advance_render_animation_node(node, 1.0f);
                collect_render_queue_records(node);
            }
            ++i;
            ++ptr;
        } while (i < 6);
        if (ctx[0x37] >= 3) {
            apply_scene_effect_track_state(ctx);
        }
    }
    flush_render_queue_records();
    time = *(f32 *)(ctx + 0x3C) - D_004703BC;
    *(f32 *)(ctx + 0x3C) = time;
    if (time <= 0.0f) {
        begin_fade_increment_and_set_ready(-1, 0);
    }
}
