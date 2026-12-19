#include "m2c_prelude.h"
#include <stddef.h>

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { unsigned __int128 a, b; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
extern RenderStateRecord *D_004706CC;
extern u32 D_004706D4;

typedef struct RenderGraphSourceNode {
    u32 unused00;
    const struct RenderGraphSourceNode *child_04;
    const struct RenderGraphSourceNode *child_08;
    u32 unused0c;
    void *timeline;
} RenderGraphSourceNode;
typedef struct RenderTimelineRecord {
    u32 word00;
    u32 flags;
    u8 before_mode[0x10];
    s16 mode;
    u8 until_sort[0xe];
    f32 sort_value;
    u8 tail[0x34];
} RenderTimelineRecord;
typedef struct { void *node; f32 key; } RenderEntry;

typedef char BoundRecordLayout[
    sizeof(RenderStateRecord) == 0x50 &&
    sizeof(RenderTimelineRecord) == 0x60 &&
    offsetof(RenderTimelineRecord, sort_value) == 0x28 &&
    offsetof(RenderTimelineRecord, mode) == 0x18 &&
    offsetof(RenderGraphSourceNode, timeline) == 0x10 &&
    sizeof(RenderEntry) == 8 ? 1 : -1];

extern s32 D_004706BC;
extern RenderEntry *D_004706C0;
extern s32 allocate_16byte_aligned_block(s32);
extern void build_render_record_from_timeline(void *, f32, void *);
extern void render_record_negative_mode(void *);
extern void render_record_nonnegative_mode(void *);
extern void set_render_dispatch_mode(s32);
extern void sort_render_queue_by_integer_key(u8 *, s32);

void build_and_dispatch_render_records_from_source_graph(const RenderGraphSourceNode *source, s32 finish, f32 time)
{
    /* The earlier child runs before this node pushes its snapshot. */
    if (source->child_08 != 0) {
        build_and_dispatch_render_records_from_source_graph(source->child_08, 0, time);
    }
    if (source->timeline != 0) {
        RenderStateRecord *current;
        RenderTimelineRecord *record;
        current = D_004706CC;
        D_004706CC = current + 1;
        current[1].a = current->a;
        current[1].pair = current->pair;
        current[1].d = current->d;
        current[1].e = current->e;
        ++D_004706D4;
        record = (RenderTimelineRecord *)(u32)allocate_16byte_aligned_block(0x60);
        record->flags = 0;
        build_render_record_from_timeline(source->timeline, time, record);
        if (record->flags & 1u) {
            s32 index = D_004706BC;
            D_004706C0[index].node = record;
            D_004706C0[D_004706BC].key = 100.0f * record->sort_value;
            D_004706BC += 1;
        }
    }
    /* This child must observe the snapshot held by the parent. */
    if (source->child_04 != 0) {
        build_and_dispatch_render_records_from_source_graph(source->child_04, 0, time);
    }
    if (source->timeline != 0) {
        --D_004706D4;
        --D_004706CC;
    }
    /* An outer render call drains the frame-local pointer queue. */
    if (finish != 0) {
        s32 index;
        s32 offset;
        if (D_004706BC > 1) {
            sort_render_queue_by_integer_key((u8 *)D_004706C0, (s32)(D_004706C0 + (D_004706BC - 1)));
        }
        set_render_dispatch_mode(1);
        index = 0;
        if (0 < D_004706BC) {
            offset = 0;
            do {
                RenderTimelineRecord *item = ((RenderEntry *)((u8 *)D_004706C0 + offset))->node;
                if (item->flags & 1u) {
                    if (item->mode >= 0) {
                        render_record_nonnegative_mode(item);
                    } else {
                        render_record_negative_mode(item);
                    }
                }
                ++index;
                offset += 8;
            } while (index < D_004706BC);
        }
        set_render_dispatch_mode(0);
        D_004706BC = 0;
    }
}
