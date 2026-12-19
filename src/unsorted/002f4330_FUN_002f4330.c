#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct { u8 pad[0x10]; u8 *header; } DrawAssets;
typedef struct { RenderRecordNode *nodes[3]; s16 style, mode; } DrawState;
extern DrawAssets *D_0047096C;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern void flush_render_queue_records(void);
extern void FUN_00133b50(s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_002f4150(DrawState *, s32);

void FUN_002f4330(u8 *state)
{
    DrawState *draw = (DrawState *)state;
    DrawAssets *assets = D_0047096C;
    RenderRecordNode *node;
    u8 *header;
    flush_render_queue_records();
    FUN_00133b50(0, 0);
    header = assets->header;
    D_00470704 = header;
    D_0047070C = 0x5000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x5000);
    D_00470238 = 0;
    node = draw->nodes[0];
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    node = draw->nodes[1];
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    node = draw->nodes[2];
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    flush_render_queue_records();
    if (draw->mode == 2) {
        s32 style;
        FUN_002f4150(draw, draw->style);
        style = draw->style;
        switch (style) {
        case 0: break;
        case 4: break;
        case 6: break;
        default: return;
        }
    }
}
