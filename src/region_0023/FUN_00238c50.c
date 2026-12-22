#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 v[4]; } GalleryGlyphVector;
typedef struct GalleryGlyph {
    f32 rotation;
    u32 flags;
    u8 fields08[0x38];
    f32 u0, v0, u1, v1;
    GalleryGlyphVector color;
} GalleryGlyph;
typedef struct { u8 f00[0x1C]; void **timelines; } GalleryGlyphArchive;
typedef struct { u8 f00[0xE88]; GalleryGlyphArchive *archive; } GalleryGlyphContext;
typedef char GalleryRecordLayout[
    sizeof(GalleryGlyph) == 0x60 && offsetof(GalleryGlyph, u0) == 0x40 &&
    offsetof(GalleryGlyphContext, archive) == 0xE88 ? 1 : -1];

extern GalleryGlyphContext *D_0046FDFC;
extern void apply_render_position_vector(const f32 *);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, void *, f32);
extern GalleryGlyph *acquire_render_record_buffer(void *, f32);
extern void enqueue_render_graph_record(GalleryGlyph *, s32);

#define NUMBER_UV(record, digit) do {        \
    (record).u0 = 24.0f * ((digit) % 5);     \
    (record).u1 = 24.0f + (record).u0;      \
    (record).v0 = 24.0f * ((digit) / 5);     \
    (record).v1 = 24.0f + (record).v0;      \
} while (0)

void FUN_00238c50(GalleryGlyph **input_slots, s32 input_group, s32 number, s32 input_type, f32 time)
{
    s32 digits[4];
    GalleryGlyphVector backwards;
    GalleryGlyphVector forwards;
    GalleryGlyphContext *context;
    s32 index;
    GalleryGlyph **slots;
    s32 group, type;
    slots = input_slots;
    group = input_group;
    type = input_type;
    context = D_0046FDFC;

    if (slots != 0) {
        s32 divisor, visible, index_digit, remaining;
        const s32 blank = -1;
        divisor = 1000;
        visible = 0;
        if (number > 9999)
            number = 9999;
        remaining = number;
        index_digit = 0;
        goto test_digits;
    split_digit:
        {
            s32 current = divisor;
            s32 quotient = remaining / current;
            digits[(u32)index_digit] = quotient;
            remaining %= current;
            divisor = current / 10;
        }
        if (digits[(u32)index_digit] != 0)
            goto visible_digit;
        if (visible)
            goto next_digit;
        digits[(u32)index_digit] = blank;
        goto next_digit;
    visible_digit:
        visible = 1;
    next_digit:
        ++index_digit;
    test_digits:
        if (index_digit < 4)
            goto split_digit;

        if (!(group & 1))
            goto render_forwards;
        {
            index = 3;
            goto test_backwards;
        backwards_digit:
            if (digits[(u32)index] != -1) {
                if (index != 3) {
                    GalleryGlyphVector *offset = &backwards;
                    /* VU0 macro code */
                    asm volatile {
                        sqc2 vf0, 0(offset)
                    }
                    backwards.v[0] = -18.0f;
                    apply_render_position_vector(backwards.v);
                }
                if (slots[(u32)index] != 0) {
                    slots[(u32)index]->flags ^= 1;
                    push_render_state_record(0);
                    {
                        GalleryGlyphArchive *archive = context->archive;
                        GalleryGlyph *glyph = slots[(u32)index];
                        u32 timeline_index = (u32)type + ((u32)group * 3 + 0x40);
                        build_render_record_from_timeline(archive->timelines[timeline_index], glyph, time);
                    }
                    pop_render_state_record();
                } else {
                    GalleryGlyphArchive *archive = context->archive;
                    u32 timeline_index = (u32)type + ((u32)group * 3 + 0x40);
                    slots[(u32)index] = acquire_render_record_buffer(archive->timelines[timeline_index], time);
                }
                NUMBER_UV(*slots[(u32)index], digits[(u32)index]);
            } else if (slots[(u32)index] != 0) {
                enqueue_render_graph_record(slots[(u32)index], 1);
                slots[(u32)index] = 0;
            }
            --index;
        test_backwards:
            if (index >= 0)
                goto backwards_digit;
            return;
        }
    render_forwards:
        {
            index = 0;
            goto test_forwards;
        forwards_digit:
            if (digits[(u32)index] != -1) {
                if (slots[(u32)index] != 0) {
                    slots[(u32)index]->flags ^= 1;
                    push_render_state_record(0);
                    {
                        GalleryGlyphArchive *archive = context->archive;
                        GalleryGlyph *glyph = slots[(u32)index];
                        u32 timeline_index = (u32)type + ((u32)group * 3 + 0x40);
                        build_render_record_from_timeline(archive->timelines[timeline_index], glyph, time);
                    }
                    pop_render_state_record();
                } else {
                    GalleryGlyphArchive *archive = context->archive;
                    u32 timeline_index = (u32)type + ((u32)group * 3 + 0x40);
                    slots[(u32)index] = acquire_render_record_buffer(archive->timelines[timeline_index], time);
                }
                NUMBER_UV(*slots[(u32)index], digits[(u32)index]);
                if (index != 3) {
                    GalleryGlyphVector *offset = &forwards;
                    /* VU0 macro code */
                    asm volatile {
                        sqc2 vf0, 0(offset)
                    }
                    forwards.v[0] = 18.0f;
                    apply_render_position_vector(forwards.v);
                }
            } else if (slots[(u32)index] != 0) {
                enqueue_render_graph_record(slots[(u32)index], 1);
                slots[(u32)index] = 0;
            }
            ++index;
        test_forwards:
            if (index < 4)
                goto forwards_digit;
        }
    }
}
