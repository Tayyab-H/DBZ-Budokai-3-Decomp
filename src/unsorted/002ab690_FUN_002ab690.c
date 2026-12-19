#include "m2c_prelude.h"

typedef union {
    s128 alignment;
    struct { f32 x, y, z, w; } xyzw;
} OverlayVector;

typedef struct {
    s32 slot;
} OverlaySource;

typedef struct {
    OverlaySource *source;
    u8 pad4[0x24];
    s8 side;
} OverlayTask;

typedef struct {
    s32 enabled;
    u8 *translation;
    s32 image;
    s32 format;
    u32 state;
    u32 flags;
    u8 pad18[0x18];
    OverlayVector first_modulation;
    OverlayVector second_modulation;
    u8 pad50[0x10];
    OverlayVector first_point;
    OverlayVector second_point;
    u8 pad80[0x10];
    OverlayVector color;
    u8 padA0[0x20];
    u64 packet_first;
    u64 packet_second;
} OverlayRecord;

typedef char OverlayVectorIsQuadword[1 - 2 * (sizeof(OverlayVector) != 16)];
typedef char OverlayRecordSizeIsD0[1 - 2 * (sizeof(OverlayRecord) != 0xD0)];

extern OverlayRecord D_005BC9E0[][2];
void set_resource_translation_context(u8 *, s32);
void queue_zbuf_register_update(u32, u32);
void FUN_00136e80(u32, const void *, s32, u64, u64);
void emit_transformed_render_vertex(const OverlayVector *, const OverlayVector *, const OverlayVector *);
void append_two_modulated_vu_render_records(const OverlayVector *, const OverlayVector *,
                                             const OverlayVector *, const OverlayVector *);
void flush_render_packet_batch(void);

s32 FUN_002ab690(OverlayTask *task)
{
    OverlayVector rgba, first, second;
    f32 *first_y;
    f32 *second_y;
    OverlayRecord *record;
    /* The callback supplies its scene slot and side. */
    record = &D_005BC9E0[task->source->slot][task->side];
    if (record->translation != 0)
        set_resource_translation_context(record->translation, record->format);
    queue_zbuf_register_update(2, (record->flags & 0x40) != 0);
    record->state |= 0x402;
    if (record->enabled != 0 && record->image != -1) {
        rgba = record->color;
        FUN_00136e80(record->state, 0, record->image, record->packet_first, record->packet_second);
        emit_transformed_render_vertex(&record->first_point, &rgba, &record->first_modulation);
        emit_transformed_render_vertex(&record->second_point, &rgba, &record->second_modulation);
        if (record->flags & 0x80) {
            /* Draw the two vertically offset outline passes. */
            rgba.xyzw.w *= 0.25f;
            first_y = &first.xyzw.y;
            second_y = &second.xyzw.y;
            first.xyzw.x = record->first_point.xyzw.x;
            *first_y = record->first_point.xyzw.y;
            first.xyzw.z = record->first_point.xyzw.z;
            first.xyzw.w = record->first_point.xyzw.w;
            second.xyzw.x = record->second_point.xyzw.x;
            *second_y = record->second_point.xyzw.y;
            second.xyzw.z = record->second_point.xyzw.z;
            second.xyzw.w = record->second_point.xyzw.w;
            *first_y -= 1.0f;
            *second_y -= 1.0f;
            emit_transformed_render_vertex(&first, &rgba, &record->first_modulation);
            emit_transformed_render_vertex(&second, &rgba, &record->second_modulation);
            *first_y += 2.0f;
            *second_y += 2.0f;
            emit_transformed_render_vertex(&first, &rgba, &record->first_modulation);
            emit_transformed_render_vertex(&second, &rgba, &record->second_modulation);
        }
    } else {
        rgba = record->color;
        FUN_00136e80(record->state & ~0x24u, 0, -1, record->packet_first, 0);
        append_two_modulated_vu_render_records(&record->first_point, &rgba, &record->second_point, &rgba);
        if (record->flags & 0x80) {
            /* Draw the two vertically offset outline passes. */
            rgba.xyzw.w *= 0.25f;
            first_y = &first.xyzw.y;
            second_y = &second.xyzw.y;
            first.xyzw.x = record->first_point.xyzw.x;
            *first_y = record->first_point.xyzw.y;
            first.xyzw.z = record->first_point.xyzw.z;
            first.xyzw.w = record->first_point.xyzw.w;
            second.xyzw.x = record->second_point.xyzw.x;
            *second_y = record->second_point.xyzw.y;
            second.xyzw.z = record->second_point.xyzw.z;
            second.xyzw.w = record->second_point.xyzw.w;
            *first_y -= 1.0f;
            *second_y -= 1.0f;
            append_two_modulated_vu_render_records(&first, &rgba, &second, &rgba);
            *first_y += 2.0f;
            *second_y += 2.0f;
            append_two_modulated_vu_render_records(&first, &rgba, &second, &rgba);
        }
    }
    flush_render_packet_batch();
    queue_zbuf_register_update(2, 0);
    return 1;
}
