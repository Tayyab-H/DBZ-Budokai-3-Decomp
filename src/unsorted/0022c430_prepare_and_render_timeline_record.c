#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { unsigned __int128 a, b; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
extern RenderStateRecord *D_004706CC;
extern u32 D_004706D4;

typedef union {
    unsigned __int128 align;
    struct {
        u32 reserved00;
        u32 flags;
        u8 reserved08[0x10];
        s16 mode;
        u8 rest1a[0x46];
    } fields;
} TimelineRecord;
extern void *memset_001258f8(void *, s32, u32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_nonnegative_mode(void *), render_record_negative_mode(void *);

void prepare_and_render_timeline_record(void *timeline, f32 time)
{
    RenderStateRecord *current;
    TimelineRecord record;
    memset_001258f8(&record, 0, sizeof(record));
    current = D_004706CC;
    D_004706CC = current + 1;
    current[1].a = current->a;
    current[1].pair = current->pair;
    current[1].d = current->d;
    current[1].e = current->e;
    ++D_004706D4;
    build_render_record_from_timeline(timeline, &record, time);
    --D_004706D4;
    --D_004706CC;
    if (record.fields.flags & 1u) {
        if (record.fields.mode >= 0)
            render_record_nonnegative_mode(&record);
        else
            render_record_negative_mode(&record);
    }
}
