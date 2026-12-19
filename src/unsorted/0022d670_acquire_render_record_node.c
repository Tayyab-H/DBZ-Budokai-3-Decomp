#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderRecordNode {
    void *context_00;
    u32 flags_04;
    s32 update_mask_08;
    u32 update_modes_0c;
    f32 value_10;
    s32 cached_track_index_14;
    s32 cached_track_index_18;
    s32 cached_track_index_1c;
    s32 cached_track_index_20;
    s32 cached_track_index_24;
    struct RenderRecordNode *link_28;
    struct RenderRecordNode *link_2c;
    void *record_30;
    u8 bytes_34_3f[0x0c];
} RenderRecordNode;
typedef struct { f32 x, y, z, w; } Vec4;
typedef unsigned __int128 Block;
typedef struct { Block b, c; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
typedef char Layout[(sizeof(RenderStateRecord)==0x50 && sizeof(RenderRecordNode)==0x40 && offsetof(RenderRecordNode,record_30)==0x30)?1:-1];

extern RenderRecordNode **D_004706E0;
extern u32 D_004706E4, D_004706EC;
extern void **D_004706AC;
extern u32 D_004706B0, D_004706B8;
extern RenderStateRecord *D_004706CC;
extern u32 D_004706D4;
extern s32 *D_004706D0;
extern u32 D_004706D8;
extern void *memset_001258f8(void *, s32, u32);
extern void build_render_record_from_timeline(void *, void *, f32);

RenderRecordNode *acquire_render_record_node(void *timeline, f32 value)
{
    RenderRecordNode *node = D_004706E0[D_004706E4];
    if (++D_004706E4 == D_004706EC)
        D_004706E4 = 0;
    memset_001258f8(node, 0, sizeof(*node));
    if (timeline != 0) {
        RenderStateRecord *current = D_004706CC;
        s32 *mask;
        s16 all_bits = -1;
        void *record;
        u32 read_record;
        D_004706CC = current + 1;
        current[1].a = current[0].a;
        current[1].pair = current[0].pair;
        current[1].d = current[0].d;
        current[1].e = current[0].e;
        D_004706D4++;
        mask = D_004706D0;
        D_004706D0 = mask + 1;
        mask[1] = ((u32)mask[1]) & all_bits;
        mask[1] = 0;
        D_004706D8++;
        read_record = D_004706B0;
        record = D_004706AC[read_record];
        D_004706B0 = read_record + 1;
        if (D_004706B0 == D_004706B8)
            D_004706B0 = 0;
        memset_001258f8(record, 0, 0x60);
        if (timeline != 0)
            build_render_record_from_timeline(timeline, record, value);
        node->record_30 = record;
        node->update_modes_0c |= 1u;
        node->flags_04 |= 1u;
        node->context_00 = timeline;
        node->value_10 = value;
        node->cached_track_index_14 = -1;
        D_004706D4--;
        D_004706CC--;
        D_004706D8--;
        D_004706D0--;
    }
    return node;
}
