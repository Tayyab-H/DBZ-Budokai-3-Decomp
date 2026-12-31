#include "m2c_prelude.h"
#include "render_node_graph.h"
#include "render_record_queue.h"
#include "render_state_stack.h"
#include "resource_translation_context.h"

typedef struct ModeThreeArchive {
    u8 prefix[0x14];
    const RenderGraphSourceNode **roots;
    u8 pad18[4];
    void **timelines;
} ModeThreeArchive;

typedef struct ModeThreeSide {
    u128 anchor;
    u8 pad_10[0x20];
    RenderRecordNode *nodes[8];
    void *records[6];
    u8 pad_68[8];
} ModeThreeSide;

extern u8 *D_0046FDFC;
extern u8 D_0058BF70[];
extern void *D_00470704;
extern s32 D_00470708, D_00470238;
extern u32 D_0047070C;
extern s32 FUN_0021c620(u32);
extern void FUN_0023ab60(s32, u8 *, u8 *, s32);

void FUN_0023aee0(s32 side)
{
    union { u128 aligned[2]; f32 vector[4]; } position;
    const ModeThreeArchive *archive;
    ModeThreeSide *output;
    u8 *context;
    u8 *runtime;
    u8 *runtime_owner;
    void *texture;
    s32 i;
    u128 *in;
    ModeThreeSide *out;

    {
        u32 offset;
        offset = ((u32)side << 3) - (u32)side;
        runtime_owner = D_0046FDFC;
        output = (ModeThreeSide *)(D_0058BF70 + (offset << 4) + 0x3A0);
    }
    texture = *(void **)(runtime_owner + 0xE64);
    archive = *(const ModeThreeArchive **)(runtime_owner + 0xE6C);
    context = (u8 *)(uintptr_t)(u32)FUN_0021c620(side);
    D_00470704 = texture;
    D_00470708 = 0;
    D_0047070C = 0x04001000;
    set_resource_translation_context(texture, 0x04001000);
    D_00470238 = 0;
    push_render_state_record(0);

    for (i = 0; i < 8; ++i) {
        s32 root;
        if (side & 1)
            root = 8;
        else
            root = 0;
        output->nodes[i] = build_render_node_from_source(archive->roots[root + i], 0.0f);
    }
    for (i = 0; i < 6; ++i) {
        s32 timeline;
        if (side & 1)
            timeline = 0x12;
        else
            timeline = 0x10;
        runtime = acquire_render_record_buffer(archive->timelines[timeline], 0.0f);
        output->records[i] = runtime;
    }
    sample_render_track_c_from_segment_chain(0.0f, archive->timelines[0x2F + side], &position, -1);

    in = position.aligned;
    out = output;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(in)
        sqc2 vf1, 0(out)
    }
    pop_render_state_record();
    FUN_0023ab60(side, (u8 *)output, context, 1);
}
