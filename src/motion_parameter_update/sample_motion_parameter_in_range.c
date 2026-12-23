#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    f32 x, y, z, w;
} MotionSampleVector __attribute__((aligned(16)));
typedef struct {
    MotionSampleVector rotation, translation, scale;
    s32 rotation_index, translation_index, scale_index;
    u32 auxiliary;
} MotionSampleRecord;
typedef struct {
    MotionSampleVector rotation, translation, scale;
    u8 rest[0x20];
} MotionSampleFactoryRecord;
typedef struct {
    u8 pad00[0x10];
    s32 record_count;
    MotionSampleFactoryRecord *records;
} MotionSampleFactory;
typedef struct MotionObject {
    u32 field00;
    MotionSampleFactory *factory;
} MotionObject;
typedef struct MotionObjectParameterSet {
    u32 encoded_channel_selector;
    u32 field04;
    f32 current_frame;
    f32 previous_frame;
    MotionSampleRecord *records;
} MotionObjectParameterSet;

typedef struct {
    s16 time;
    u16 angle[3];
} MotionSampleShortKey;
typedef struct {
    s32 time;
    f32 x, y, z;
} MotionSampleWordKey;
typedef struct {
    s32 field00, interpolation, count;
} MotionSampleTrack;
typedef struct {
    MotionSampleTrack *rotation, *translation;
} MotionSampleTrackPair;
typedef struct {
    MotionSampleTrack *rotation, *translation, *scale;
} MotionSampleTrackTriple;
typedef struct {
    u32 flags;
    u8 pad04[8];
    const void *table;
} MotionSampleChannel;

typedef char MotionSampleLayout[
    (sizeof(MotionSampleVector) == 0x10 && sizeof(MotionSampleRecord) == 0x40 &&
     offsetof(MotionSampleRecord, rotation_index) == 0x30 &&
     sizeof(MotionSampleFactoryRecord) == 0x50 && 
     offsetof(MotionSampleFactory, records) == 0x14 &&
     offsetof(MotionObjectParameterSet, records) == 0x10 &&
     offsetof(MotionSampleChannel, table) == 0xC &&
     sizeof(MotionSampleTrack) == 0xC &&
     sizeof(MotionSampleWordKey) == 0x10 &&
     sizeof(MotionSampleShortKey) == 8) ? 1 : -1];

extern MotionSampleChannel *D_004702EC;
extern s32 D_00470308;
extern s32 find_motion_short_track_segment(const MotionSampleTrack *, f32, s32);
extern s32 find_motion_word_track_segment(const MotionSampleTrack *, f32, s32);
extern void motion_short_angles_to_quaternion(MotionSampleVector *, u16, u16, u16);
extern void lerp_motion_quaternion_shortest_arc(f32, MotionSampleVector *,
                                               const MotionSampleVector *,
                                               const MotionSampleVector *);
extern void normalize_motion_quaternion(MotionSampleVector *, const MotionSampleVector *);

void sample_motion_parameter_in_range(MotionObject *object, MotionObjectParameterSet *set)
{
    MotionSampleVector next_rotation, next_translation, next_scale;
    s32 page = ((s32)set->encoded_channel_selector >> 16) - 1;
    MotionSampleChannel *channel = D_004702EC;
    const s16 *mapping = (const s16 *)((u32)object + ((u32)page << 9) + 0x4B0U);
    s32 count = object->factory->record_count;
    s32 mapped;
    s32 element = 0;
    const MotionSampleTrack *track;
    MotionSampleRecord *output;
    const MotionSampleShortKey *short_key, *next_short;

    goto elements_test;
elements_body:
    mapped = mapping[element];
    if (mapped < 0)
        goto missing_element;
    output = &set->records[element];
    if (!(channel->flags & 1))
        goto missing_rotation;
    if (channel->flags & 0x10)
        track = ((const MotionSampleTrackTriple *)channel->table)[mapped].rotation;
    else
        track = ((const MotionSampleTrackPair *)channel->table)[mapped].rotation;
    if (track == 0)
        goto missing_rotation;
    {
        s32 key = find_motion_short_track_segment(track, set->current_frame, output->rotation_index);
        output->rotation_index = key;
        short_key = (const MotionSampleShortKey *)((const u8 *)track + ((u32)key << 3) + sizeof(*track));
    }
    {
        u16 x = short_key->angle[0];
        u16 y = short_key->angle[1];
        u16 z = short_key->angle[2];
        motion_short_angles_to_quaternion(&output->rotation, x, y, z);
    }
    if ((f32)short_key->time == set->current_frame)
        goto translation;
    next_short = short_key + 1;
    if (short_key->angle[0] != next_short->angle[0] ||
        short_key->angle[1] != next_short->angle[1] ||
        short_key->angle[2] != next_short->angle[2]) {
        u16 x = next_short->angle[0];
        u16 y = next_short->angle[1];
        u16 z = next_short->angle[2];
        motion_short_angles_to_quaternion(&next_rotation, x, y, z);
        lerp_motion_quaternion_shortest_arc((set->current_frame - (f32)short_key->time) /
                                            (f32)(next_short->time - short_key->time),
                                            &output->rotation, &output->rotation, &next_rotation);
        normalize_motion_quaternion(&output->rotation, &output->rotation);
    }
    goto translation;
missing_rotation:
    if (D_00470308 != 1) {
        const MotionSampleVector *from = &object->factory->records[element].rotation;
        MotionSampleVector *to = &output->rotation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(to)
        }
    }

translation:
    if (channel->flags & 1) {
        const MotionSampleTrack *stored_translation;
        if (channel->flags & 0x10) {
            const MotionSampleTrackTriple *table = channel->table;
            stored_translation = table[mapped].translation;
        } else {
            const MotionSampleTrackPair *table = channel->table;
            stored_translation = table[mapped].translation;
        }
        track = stored_translation;
    } else {
        track = ((MotionSampleTrack *const *)channel->table)[mapped];
    }
    if (track != 0) {
        s32 cursor = find_motion_word_track_segment(track, set->current_frame, output->translation_index);
        MotionSampleVector *value;
        const u8 *key_base;
        const MotionSampleWordKey *key, *next;
        s32 interpolation;
        u32 selected_key_address;
        output->translation_index = cursor;
        value = &output->translation;
        key_base = (const u8 *)track + ((u32)cursor << 4);
        key = (const MotionSampleWordKey *)(key_base + sizeof(*track));
        output->translation.x = *(const f32 *)(key_base + 0x10);
        output->translation.y = *(const f32 *)(key_base + 0x14);
        output->translation.z = *(const f32 *)(key_base + 0x18);
        output->translation.w = 1.0f;
        selected_key_address = ((u32)cursor << 4) + (u32)track;
        if ((f32)*(const s32 *)(selected_key_address + 0xCU) == set->current_frame)
            goto scale;
        interpolation = track->interpolation;
        if (interpolation == 2)
            goto scale;
        if (interpolation == 1)
            goto translate_blend;
        switch (interpolation) {
        case 0:
            break;
        default:
            goto scale;
        }
translate_blend:
        next = key + 1;
        next_translation.x = next->x;
        next_translation.y = next->y;
        next_translation.z = next->z;
        next_translation.w = 1.0f;
        {
            f32 fraction = (set->current_frame - (f32)key->time) /
                           (f32)(s32)((u32)next->time - (u32)key->time);
            const MotionSampleVector *next_value = &next_translation;
            u32 bits;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(value)
                lqc2 vf2, 0(next_value)
                mfc1 bits, fraction
                qmtc2 bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(value)
            }
        }
    } else if (D_00470308 != 1) {
        MotionSampleVector *value = &output->translation;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(value)
        }
    }

scale:
    if (channel->flags & 0x10) {
        s32 cursor;
        MotionSampleVector *value;
        const u8 *key_base;
        const MotionSampleWordKey *key, *next;
        s32 interpolation;
        u32 selected_scale_key_address;
        const MotionSampleTrackTriple *table = channel->table;
        if (table[mapped].scale == 0)
            goto missing_scale;
        {
            const MotionSampleTrackTriple *selected_scale_table = channel->table;
            track = selected_scale_table[mapped].scale;
        }
        cursor = find_motion_word_track_segment(track, set->current_frame, output->scale_index);
        output->scale_index = cursor;
        value = &output->scale;
        key_base = (const u8 *)track + ((u32)cursor << 4);
        key = (const MotionSampleWordKey *)(key_base + sizeof(*track));
        output->scale.x = *(const f32 *)(key_base + 0x10);
        output->scale.y = *(const f32 *)(key_base + 0x14);
        output->scale.z = *(const f32 *)(key_base + 0x18);
        output->scale.w = 1.0f;
        selected_scale_key_address = ((u32)cursor << 4) + (u32)track;
        if ((f32)*(const s32 *)(selected_scale_key_address + 0xCU) == set->current_frame)
            goto next_element;
        interpolation = track->interpolation;
        if (interpolation == 2)
            goto next_element;
        if (interpolation == 1)
            goto scale_blend;
        switch (interpolation) {
        case 0:
            break;
        default:
            goto next_element;
        }
scale_blend:
        next = key + 1;
        next_scale.x = next->x;
        next_scale.y = next->y;
        next_scale.z = next->z;
        next_scale.w = 1.0f;
        {
            f32 fraction = (set->current_frame - (f32)key->time) /
                           (f32)(s32)((u32)next->time - (u32)key->time);
            const MotionSampleVector *next_value = &next_scale;
            u32 bits;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(value)
                lqc2 vf2, 0(next_value)
                mfc1 bits, fraction
                qmtc2 bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz acc, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(value)
            }
        }
        goto next_element;
    }
missing_scale:
    if (D_00470308 != 1) {
        const MotionSampleVector *from = &object->factory->records[element].scale;
        MotionSampleVector *to = &output->scale;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(to)
        }
    }
    goto next_element;

missing_element:
    if (D_00470308 != 1) {
        MotionSampleRecord *fallback = &set->records[element];
        {
        const MotionSampleFactory *rotation_factory = object->factory;
        const MotionSampleVector *rotation = &rotation_factory->records[element].rotation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(rotation)
            sqc2 vf1, 0(fallback)
        }
        }
        {
        MotionSampleVector *translation_value = &fallback->translation;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(translation_value)
        }
        }
        {
        const MotionSampleFactory *scale_factory = object->factory;
        const MotionSampleVector *scale_value = &scale_factory->records[element].scale;
        MotionSampleVector *scale_target = &fallback->scale;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(scale_value)
            sqc2 vf1, 0(scale_target)
        }
        }
        fallback->rotation_index = -1;
        fallback->translation_index = -1;
        fallback->scale_index = -1;
    }
next_element:
    ++element;
elements_test:
    if (element < count)
        goto elements_body;
}