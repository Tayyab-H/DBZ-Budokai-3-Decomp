#include "m2c_prelude.h"
#include <stddef.h>

/* Same node prefix and prototype as the accepted definition at 0022C060. */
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
    RenderRecordNode *front[4];
    u8 other10[0x30];
    RenderRecordNode *back[2];
    u8 other48[0x16];
    u8 selected;
    u8 other5f[9];
    f32 timer;
} MenuStep;
typedef char offsets_match[(offsetof(MenuStep,back)==0x40 && offsetof(MenuStep,selected)==0x5e &&
    offsetof(MenuStep,timer)==0x68) ? 1 : -1];
typedef void (*TaskStep)(u8 *);

void set_resource_translation_context(u8 *, s32);
void advance_render_animation_node(RenderRecordNode *, f32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
void FUN_00283d00(s32, s32, s32, s32);
void FUN_00283bd0(s32);
void FUN_002b8070(u8 *);
extern u8 *D_0047090C;
extern s32 D_00470704, D_0047070C, D_00470708, D_00470238;
extern f32 D_004703BC;
extern s16 D_00455350[];
extern u8 D_004DFB19[];

void FUN_002b8260(u8 *task)
{
    MenuStep *state = *(MenuStep **)(task + 0x30);
    u8 *resource = *(u8 **)(D_0047090C + 0x0c);
    u8 *manager;
    f32 remaining;
    s32 item;
    TaskStep callback;
    D_00470704 = (s32)resource;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x1000);
    manager = D_0047090C;
    D_00470238 = 0;
    {
        RenderRecordNode *nodes[6] = {0};
        RenderRecordNode *node;
        s32 i;
        nodes[0] = state->front[0];
        nodes[1] = state->front[1];
        nodes[2] = state->front[2];
        nodes[3] = state->front[3];
        nodes[4] = state->back[0];
        nodes[5] = state->back[1];
        resource = *(u8 **)(manager + 0x0c);
        D_00470704 = (s32)resource;
        D_0047070C = 0x1000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x1000);
        D_00470238 = 0;
        for (i = 0; i < 6; ++i) {
            node = nodes[i];
            if (node) {
                advance_render_animation_node(node, 1.0f);
                collect_render_queue_records((u8 *)node);
            }
        }
    }
    flush_render_queue_records();
    remaining = state->timer - D_004703BC;
    state->timer = remaining;
    if (remaining <= 0.0f) {
        item = D_00455350[state->selected];
        FUN_00283d00(0x2000, item, 1, 0x11403000);
        {
            s32 mode = D_004DFB19[item] > 0 ? 0 : 1;
            FUN_00283bd0(mode);
        }
        if (FUN_002b8070 == 0) {
            callback = 0;
        } else {
            callback = FUN_002b8070;
        }
        *(TaskStep *)(task + 0x1c) = callback;
    }
}
