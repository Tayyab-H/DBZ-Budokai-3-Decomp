#include "m2c_prelude.h"
#include "render_node_graph.h"

typedef struct {
    u8 reserved_00[0x14];
    const RenderGraphSourceNode **graph;
    u32 reserved_18;
    void **timelines;
} MenuRenderResources;

typedef struct {
    MenuRenderResources *res;
    u8 *translation_base;
    u8 reserved_08[0xC];
    RenderRecordNode *background;
    RenderRecordNode *selected_left;
    RenderRecordNode *overlay;
    RenderRecordNode *row_0;
    RenderRecordNode *row_3;
    RenderRecordNode *selected_right;
    RenderRecordNode *row_13;
    RenderRecordNode *row_16;
    RenderRecordNode *row_19;
    RenderRecordNode *row_22;
    RenderRecordNode *row_25;
    u8 reserved_40[0x21C];
    s16 selected;
    s16 last_selected;
} MenuRenderContext;

extern s16 D_004E05F8[];
/* Stage codes are 0..12, with -1 on the initial refresh.
 * The original linker table stores a zero pair immediately before
 * the named first-stage symbols. The mapped blob includes that pair. */
extern const u8 D_0046B840[0x3A];
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern void set_resource_translation_context(u8 *, s32);
extern void update_gs_display_mode(s32);
extern void set_render_runtime_word_00470714(s32);
extern void FUN_00286c50(u8 *);

void FUN_00286a30(MenuRenderContext *ctx)
{
    if (D_004E05F8[0] != 0) {
        update_gs_display_mode(3);
        set_render_runtime_word_00470714(1);
    } else {
        update_gs_display_mode(0);
        set_render_runtime_word_00470714(0);
    }
    {
        u8 *resource = ctx->translation_base;
        D_00470704 = resource;
        D_0047070C = 0x7000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x7000);
        D_00470238 = 0;
    }
    ctx->background = build_render_node_from_source(ctx->res->graph[0], 0.0f);
    ctx->overlay = build_render_node_from_source(ctx->res->graph[12], 0.0f);
    ctx->row_0 = acquire_render_record_node(ctx->res->timelines[0], 0.0f);
    ctx->row_3 = acquire_render_record_node(ctx->res->timelines[3], 0.0f);
    ctx->row_13 = acquire_render_record_node(ctx->res->timelines[13], 0.0f);
    ctx->row_16 = acquire_render_record_node(ctx->res->timelines[16], 0.0f);
    ctx->row_19 = acquire_render_record_node(ctx->res->timelines[19], 0.0f);
    ctx->row_22 = acquire_render_record_node(ctx->res->timelines[22], 0.0f);
    ctx->row_25 = acquire_render_record_node(ctx->res->timelines[25], 0.0f);
    if (ctx->last_selected != ctx->selected) {
        ctx->last_selected = ctx->selected;
        {
        u8 *resource = ctx->translation_base;
        D_00470704 = resource;
        D_0047070C = 0x7000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x7000);
        D_00470238 = 0;
    }
        if (ctx->selected_left != 0)
            collect_render_node_graph(ctx->selected_left, 1);
        ctx->selected_left = acquire_render_record_node(ctx->res->timelines[D_0046B840[0x20 + ctx->selected * 2]], 0.0f);
        if (ctx->selected_right != 0)
            collect_render_node_graph(ctx->selected_right, 1);
        ctx->selected_right = acquire_render_record_node(ctx->res->timelines[D_0046B840[0x21 + ctx->selected * 2]], 0.0f);
    }
    FUN_00286c50((u8 *)ctx);
}