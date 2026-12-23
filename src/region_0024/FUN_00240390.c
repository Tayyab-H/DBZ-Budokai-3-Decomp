#include "m2c_prelude.h"

typedef struct FileRequest FileRequest;
typedef struct TcbRecord TcbRecord;

typedef struct {
    s32 primary[4];
    s32 frame[4];
    u8 unused20[0x88];
    s32 overlay[4];
    u8 unusedB8[0xA8];
    s32 effects[4];
} RenderSideIndices;
typedef struct {
    s32 id;
    s32 reserved[3];
} RenderBorderIndex;
typedef struct {
    void *primary;
    void *effects;
    void *variant;
    void *node;
    void *overlay;
    u8 padding_14[0x38];
    void *border;
    u8 padding_50[0x14];
} ResourceSideSlot;

typedef struct {
    u8 pad00[0xDF0];
    s16 mode;
    u8 padDF2[0x92];
    u8 *translation;
    u8 *render_blob;
    u8 *dispatch_data[4];
    u8 *timeline_blob;
    u8 padEA0[0x20];
    u8 *side_context[4];
} ResourceRuntime;

extern FileRequest *D_0058BF50[];
extern u8 *D_0058BF60[];
extern u8 D_0058BF70[0x640];
extern f32 D_0058BF74[];
extern f32 D_0058C4D0[], D_0058C4D4[], D_0058C4D8[], D_0058C4DC[];
extern s32 D_0046AC40[];
extern const char D_0046AC60[];
extern ResourceRuntime *D_0046FDFC;
extern u8 *D_00470570, *D_00470704;
extern u32 D_00470238, D_00470708, D_0047070C;

extern void release_file_request(FileRequest *, s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void *memset_001258f8(void *, s32, u32);
extern void *memcpy_00125740(void *, const void *, u32);
extern void push_render_state_record(const void *);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern void set_resource_translation_context(u8 *, s32);
extern s32 FUN_0021c610(void);
extern s32 FUN_0021c660(s32);
extern s32 FUN_0021c280(s32);
extern void FUN_0023aee0(s32);
extern void FUN_002541d0(void *);
extern void FUN_0023f370(void);
extern s32 acquire_render_record_buffer(s32, f32);
extern s32 build_render_node_from_source(s32, f32);
extern void enqueue_render_graph_record(s32, s32);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_b_from_segment_chain(f32, void *, void *, s32);
extern TcbRecord *register_tcb(void (*)(TcbRecord *), void (*)(TcbRecord *), u32, u32, u32, const char *);

#define PTR(base, offset) (*(u8 **)((u8 *)(base) + (offset)))
#define WORD(base, offset) (*(s32 *)((u8 *)(base) + (offset)))
#define HALF(base, offset) (*(s16 *)((u8 *)(base) + (offset)))
#define FLOAT(base, offset) (*(f32 *)((u8 *)(base) + (offset)))

void FUN_00240390(void)
{
    ResourceRuntime *runtime = D_0046FDFC;
    s32 i;
    s32 side;
    s32 row;
    for (i = 0; i < WORD(D_00470570, 0x88D8); ++i) {
        FileRequest **pending = &D_0058BF50[i];
        if (*pending != NULL) {
            D_0058BF60[i] = PTR(*pending, 0x40);
            PTR(*pending, 0x40) = NULL;
            runtime->dispatch_data[i] = PTR(D_0058BF60[i], 0x50);
            release_file_request(*pending, 0);
            D_0058BF50[i] = NULL;
            dispatch_registered_resource_format(runtime->dispatch_data[i]);
        }
    }

    memset_001258f8(D_0058BF70, 0, 0x640);
    push_render_state_record(NULL);
    load_default_render_state_record(NULL);
    for (side = 0; side < WORD(D_00470570, 0x88D8); ++side) {
        ResourceSideSlot *slot;
        u8 *translation;
        s32 variant;
        u8 *record;
        const RenderSideIndices *side_indices;        slot = (ResourceSideSlot *)(D_0058BF70 + 0x210 + (u32)side * 0x64);
        translation = runtime->translation;
        D_00470704 = translation;
        D_0047070C = 0x04010000;
        D_00470708 = 0;
        set_resource_translation_context(translation, 0x04010000);
        D_00470238 = 0;

        if (*(const s16 *)(u32)FUN_0021c610() == 2) {
            variant = side + 0xA2;
        } else {
            variant = side + 0x9E;
        }
        slot->variant = (void *)(u32)acquire_render_record_buffer(WORD(PTR(runtime->render_blob, 0x1C), variant * 4), 0.0f);
        slot->primary = (void *)(u32)acquire_render_record_buffer(((RenderSideIndices *)PTR(runtime->render_blob, 0x1C))->primary[side], 0.0f);
        side_indices = (const RenderSideIndices *)PTR(runtime->render_blob, 0x1C);
        slot->effects = (void *)(u32)acquire_render_record_buffer(side_indices->effects[side], 0.0f);
        side_indices = (const RenderSideIndices *)PTR(runtime->render_blob, 0x1C);
        record = (u8 *)(u32)acquire_render_record_buffer(side_indices->frame[side], 0.0f);
        FLOAT(D_0058BF70, 0) = FLOAT(record, 0x38) - FLOAT(record, 0x30);
        D_0058BF74[0] = FLOAT(record, 0x3C) - FLOAT(record, 0x34);
        {
            const u8 *source = record + 0x20;
            u8 *destination = D_0058BF70 + 0x10 + side * 0x10;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(destination)
            }
        }
        memcpy_00125740(D_0058BF70 + 0x50 + side * 0x10, record + 0x40, 0x10);
        enqueue_render_graph_record((s32)record, 1);
        FUN_0021c660(side);
        slot->border = (void *)(u32)acquire_render_record_buffer(((const RenderBorderIndex *)(PTR(runtime->render_blob, 0x1C) + 0xB0))[side].id, 0.0f);
        side_indices = (const RenderSideIndices *)PTR(runtime->render_blob, 0x1C);
        slot->overlay = (void *)(u32)acquire_render_record_buffer(side_indices->overlay[side], 0.0f);
        if (runtime->dispatch_data[side] != NULL) {
            sample_render_track_c_from_segment_chain(0.0f, PTR(PTR(runtime->timeline_blob, 0x1C), (D_0046AC40[0] + side) * 4), D_0058BF70 + 0x90 + side * 0x60, 0);
            sample_render_track_d_from_segment_chain(0.0f, PTR(PTR(runtime->timeline_blob, 0x1C), (D_0046AC40[0] + side) * 4), D_0058BF70 + 0xB0 + side * 0x60, 0);
            sample_render_track_b_from_segment_chain(0.0f, PTR(PTR(runtime->timeline_blob, 0x1C), (D_0046AC40[0] + side) * 4), D_0058BF70 + 0xD0 + side * 0x60, 0);
        }
        if (FUN_0021c280(0x00100000)) {
            s32 index;
            if (side & 1) {
                index = 0x30;
            } else {
                index = 0x2F;
            }
            slot->node = (void *)(u32)build_render_node_from_source(WORD(PTR(runtime->render_blob, 0x14), index * 4), 0.0f);
        }
        if (runtime->mode == 3) {
            FUN_0023aee0(side);
        }
        if (runtime->side_context[side] != NULL) {
            FUN_002541d0(runtime->side_context[side]);
        }
    }
    pop_render_state_record();

    for (row = 0; row < 14; ++row) {
        u32 offset = (u32)row * 16U;
        u32 output = (u32)D_0058BF70 + offset;
        u8 *resource = runtime->render_blob;
        if ((output + 0x560U) != 0 && resource != NULL) {
            const f32 *source = (const f32 *)(PTR(PTR(PTR(resource, 0x24), 0x10), 0x1C) + row * 0x20);
            FLOAT(D_0058C4D0, offset) = source[0];
            FLOAT(D_0058C4D4, offset) = source[1];
            FLOAT(D_0058C4D8, offset) = source[2];
            FLOAT(D_0058C4DC, offset) = source[3];
        }
    }
    if (runtime->mode == 3) {
        register_tcb((void (*)(TcbRecord *))FUN_0023f370, NULL, 0x3A10, 0x1000, 0x02000008, D_0046AC60);
    }
}
