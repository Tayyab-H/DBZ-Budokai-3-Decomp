#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct tcb_record tcb_record;
struct tcb_record {
    u8 pad[0x1c];
    void (*step)(tcb_record *);
    u8 gap[0x10];
    void *payload;
};
typedef struct {
    RenderRecordNode *nodes[3];
    s16 style, phase, choice, pad12;
    f32 timer;
} Panel;
typedef struct {
    u8 pad00[0x14];
    const RenderGraphSourceNode **sources;
    u8 pad18[4];
    void **animations;
} Bank;
typedef struct {
    u8 pad[0xc];
    Bank *bank;
    u8 *header;
} Assets;
extern s8 D_004B4B63[];
extern u16 D_00492FCE[];
extern Assets *D_0047096C;
extern f32 D_004E0614[];
extern u8 *D_00470704;
extern s32 D_0047070C, D_00470708, D_00470238;
extern void FUN_002f4330(u8 *);
extern void FUN_002f4460(tcb_record *);
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern RenderRecordNode *acquire_render_record_node(void *, f32);
extern RenderRecordNode *build_render_node_from_source(const RenderGraphSourceNode *, f32);
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
#define ACTIVATE(assets) do { \
    u8 *base = (assets)->header; \
    D_00470704 = base; \
    D_0047070C = 0x5000; \
    D_00470708 = 0; \
    set_resource_translation_context(base, 0x5000); \
    D_00470238 = 0; \
} while (0)
#define CUE(kind) do { \
    FUN_00143f20(0, 0, D_004E0614[0]); \
    if (!(D_004E0614[0] <= 0.0f)) \
        FUN_00143d60(0, 0, (kind), 0); \
} while (0)

void FUN_002f44e0(u8 *task)
{
    tcb_record *record = (tcb_record *)task;
    Panel *panel = (Panel *)record->payload;
    Assets *assets;
    u32 keys;
    FUN_002f4330((u8 *)panel);
    /* The EE input records live at fixed addresses in shared BSS. Keep the
       stock signed-byte selector and address calculation, including its fallback
       behavior for a selector outside the two usual controller records. */
    keys = *(const u16 *)((u32)D_00492FCE + (u32)*D_004B4B63 * 0xB8u);
    if (keys & 0x4000) {
        assets = D_0047096C;
        ACTIVATE(assets);
        if (panel->nodes[0] != 0)
            collect_render_node_graph((CollectRenderNode *)panel->nodes[0],1);
        panel->nodes[0] = acquire_render_record_node(assets->bank->animations[60],0.0f);
        switch (panel->style) {
        case 0: case 4: case 6:
            if (panel->nodes[1] != 0)
                collect_render_node_graph((CollectRenderNode *)panel->nodes[1],1);
            panel->nodes[1] = build_render_node_from_source(assets->bank->sources[5],0.0f);
            if (panel->nodes[2] != 0) {
                collect_render_node_graph((CollectRenderNode *)panel->nodes[2],1);
                panel->nodes[2] = 0;
            }
            break;
        }
        panel->phase = 3;
        panel->timer = 30.0f;
        CUE(3);
        record->step = FUN_002f4460 == 0 ? 0 : FUN_002f4460;
    } else if (keys & 0x50) {
        if (panel->choice != 0)
            panel->choice = 0;
        else
            panel->choice = 1;
        CUE(2);
        assets = D_0047096C;
        switch (panel->style) {
        case 0: case 4: case 6:
            ACTIVATE(assets);
            if (panel->nodes[2] != 0)
                collect_render_node_graph((CollectRenderNode *)panel->nodes[2],1);
            {
                void **animations = assets->bank->animations;
                s32 index = panel->choice + 64;
                panel->nodes[2] = acquire_render_record_node(animations[index], 0.0f);
            }
            break;
        }
    }
}
