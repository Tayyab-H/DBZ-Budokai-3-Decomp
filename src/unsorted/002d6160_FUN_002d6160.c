#include "m2c_prelude.h"

typedef struct RenderNode RenderNode;
typedef struct {
    u8 prefix[0x14];
    const void **models;
    u32 reserved;
    const void **tracks;
} MenuGraph;
typedef struct {
    u8 prefix[8];
    MenuGraph *graph;
    u8 reserved[0x268];
    RenderNode *nodes[27];
} MenuState;
extern MenuState *D_00470934;
RenderNode *acquire_render_record_node(const void *, f32);
RenderNode *build_render_node_from_source(const void *, f32);

#define TRACK(dst, idx) menu->nodes[(dst - 0x274) / 4] = acquire_render_record_node(menu->graph->tracks[idx], 0.0f)
#define MODEL(dst, idx) menu->nodes[(dst - 0x274) / 4] = build_render_node_from_source(menu->graph->models[idx], 0.0f)

void FUN_002d6160(void)
{
    MenuState *menu = D_00470934;
    int i;
    int offset;
    u8 *dst;

    TRACK(0x274, 57);
    TRACK(0x288, 211);
    TRACK(0x28C, 277);
    TRACK(0x290, 275);
    TRACK(0x294, 273);
    TRACK(0x298, 271);
    MODEL(0x29C, 23);
    MODEL(0x2A0, 24);
    MODEL(0x2A4, 18);
    TRACK(0x2A8, 281);
    MODEL(0x2AC, 20);
    MODEL(0x2B0, 26);
    MODEL(0x2B4, 27);
    TRACK(0x2B8, 324);
    TRACK(0x2BC, 317);
    TRACK(0x2C0, 322);
    TRACK(0x2C4, 316);
    MODEL(0x2C8, 19);
    TRACK(0x2CC, 299);
    i = 0;
    offset = 0;
    dst = (u8 *)menu;
    do {
        *(RenderNode **)(dst + 0x2D0) = acquire_render_record_node(((const void **)((u8 *)menu->graph->tracks + offset))[303], 0.0f);
        ++i;
        offset += 4;
        dst += 4;
    } while (i < 4);
    TRACK(0x278, 119);
    TRACK(0x27C, 116);
    TRACK(0x280, 117);
    TRACK(0x284, 118);
}
