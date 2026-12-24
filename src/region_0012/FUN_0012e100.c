#include "common.h"
#include <stddef.h>

typedef union {
    u128 aligned;
    f32 lane[4];
    u32 words[4];
} ViewChannelVector;

typedef struct {
    ViewChannelVector first, second;
    u8 pad20[0x10];
    f32 scalar, angle;
    u32 flags;
} ViewChannelSample;

typedef struct {
    s32 reserved[2];
    s32 count;
} ViewChannelTrack;

typedef struct {
    s32 frame;
    f32 x, y, z;
} ViewChannelVectorKey;

typedef struct {
    s32 frame;
    f32 value;
} ViewChannelScalarKey;

typedef struct {
    u32 flags;
    u32 reserved04;
    s32 length;
    const ViewChannelTrack *const *tracks;
} ViewChannelDescriptor;

typedef struct {
    u8 pad00[0x14];
    const ViewChannelDescriptor *channels;
} ViewChannelResource;

typedef char ViewChannelLayout[
    (sizeof(ViewChannelDescriptor) == 0x10 && sizeof(ViewChannelTrack) == 0xC &&
     sizeof(ViewChannelVectorKey) == 0x10 && sizeof(ViewChannelScalarKey) == 8 &&
     offsetof(ViewChannelSample, scalar) == 0x30 &&
     offsetof(ViewChannelSample, flags) == 0x38) ? 1 : -1];

extern s32 find_transform_channel_key(const ViewChannelTrack *, f32);
extern s32 find_signed32_motion_key(const ViewChannelTrack *, f32);

void FUN_0012e100(f32 frame, ViewChannelSample *result,
                  const ViewChannelResource *resource, s32 selector)
{
    register ViewChannelSample *output = result;
    register f32 sample_frame = frame;
    ViewChannelVector next_sample;
    const ViewChannelDescriptor *channel = &resource->channels[selector];
    const ViewChannelTrack *const *tracks = channel->tracks;
    const ViewChannelTrack *track;
    const ViewChannelVectorKey *vector_key, *next_vector;
    const ViewChannelScalarKey *scalar_key;
    u32 record_address;
    const u8 *vector_record;
    const u8 *angle_record;
    f32 ratio, angle, elapsed, next_scalar;

    if ((f32)(channel->length - 1) <= sample_frame) {
        track = tracks[0];
        vector_key = (const ViewChannelVectorKey *)((u32)track + ((u32)(track->count - 1) << 4) + 0xCU);
        {
            f32 x, y, z;
            z = vector_key->z;
            y = vector_key->y;
            x = vector_key->x;
            output->first.lane[0] = x;
            output->first.lane[1] = y;
            output->first.lane[2] = z;
        }
        output->first.words[3] = 0x3F800000u;
        output->flags |= 1;

        track = tracks[1];
        vector_key = (const ViewChannelVectorKey *)((u32)track + ((u32)(track->count - 1) << 4) + 0xCU);
        {
            f32 x, y, z;
            z = vector_key->z;
            y = vector_key->y;
            x = vector_key->x;
            output->second.lane[0] = x;
            output->second.lane[1] = y;
            output->second.lane[2] = z;
        }
        output->second.words[3] = 0x3F800000u;
        output->flags |= 1;

        track = tracks[2];
        scalar_key = (const ViewChannelScalarKey *)((u32)track + ((u32)(track->count - 1) << 3) + 0xCU);
        output->scalar = scalar_key->value;
        output->flags |= 1;

        if (channel->flags & 0x10) {
            track = tracks[3];
            scalar_key = (const ViewChannelScalarKey *)((u32)track + ((u32)(track->count - 1) << 3) + 0xCU);
            angle = scalar_key->value;
            if (angle < 0.08726647f)
                angle = 0.08726647f;
            if (!(angle <= 3.0543263f))
                angle = 3.0543263f;
            output->angle = angle;
        }
    } else {
        track = tracks[0];
        vector_record = (const u8 *)track + ((u32)find_transform_channel_key(track, sample_frame) << 4);
        vector_key = (const ViewChannelVectorKey *)(vector_record + 0xCU);
        output->first.lane[0] = *(const f32 *)(vector_record + 0x10U);
        output->first.lane[1] = *(const f32 *)(vector_record + 0x14U);
        output->first.lane[2] = *(const f32 *)(vector_record + 0x18U);
        output->first.words[3] = 0x3F800000u;
        if ((f32)*(const s32 *)(vector_record + 0xCU) != sample_frame) {
            next_vector = vector_key + 1;
            elapsed = sample_frame - (f32)vector_key->frame;
            ratio = elapsed / (f32)(s32)((u32)next_vector->frame - (u32)vector_key->frame);
            next_sample.lane[0] = next_vector->x;
            next_sample.lane[1] = next_vector->y;
            next_sample.lane[2] = next_vector->z;
            next_sample.words[3] = 0x3F800000u;
            {
                const f32 *source = next_sample.lane;
                u32 bits;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(output)
                    lqc2 vf2, 0(source)
                    mfc1 bits, ratio
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz ACC, vf1, vf0x
                    vmaddx.xyz vf1, vf2, vf3x
                    sqc2 vf1, 0(output)
                }
            }
        }

        track = tracks[1];
        vector_record = (const u8 *)track + ((u32)find_transform_channel_key(track, sample_frame) << 4);
        vector_key = (const ViewChannelVectorKey *)(vector_record + 0xCU);
        output->second.lane[0] = *(const f32 *)(vector_record + 0x10U);
        output->second.lane[1] = *(const f32 *)(vector_record + 0x14U);
        output->second.lane[2] = *(const f32 *)(vector_record + 0x18U);
        output->second.words[3] = 0x3F800000u;
        if ((f32)*(const s32 *)(vector_record + 0xCU) != sample_frame) {
            next_vector = vector_key + 1;
            elapsed = sample_frame - (f32)vector_key->frame;
            ratio = elapsed / (f32)(s32)((u32)next_vector->frame - (u32)vector_key->frame);
            next_sample.lane[0] = next_vector->x;
            next_sample.lane[1] = next_vector->y;
            next_sample.lane[2] = next_vector->z;
            next_sample.lane[3] = 1.0f;
            {
                f32 *dest = output->second.lane;
                const f32 *previous = output->second.lane;
                const f32 *source = next_sample.lane;
                u32 bits;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(previous)
                    lqc2 vf2, 0(source)
                    mfc1 bits, ratio
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz ACC, vf1, vf0x
                    vmaddx.xyz vf1, vf2, vf3x
                    sqc2 vf1, 0(dest)
                }
            }
        }

        track = tracks[2];
        record_address = (u32)track + ((u32)find_signed32_motion_key(track, sample_frame) << 3);
        scalar_key = (const ViewChannelScalarKey *)(record_address + 0xCU);
        output->scalar = *(const f32 *)(record_address + 0x10U);
        output->flags |= 1;
        if ((f32)*(const s32 *)(record_address + 0xCU) != sample_frame) {
            elapsed = sample_frame - (f32)scalar_key->frame;
            ratio = elapsed / (f32)(s32)((u32)scalar_key[1].frame - (u32)scalar_key->frame);
            next_scalar = scalar_key[1].value;
            output->scalar = output->scalar * (1.0f - ratio) + next_scalar * ratio;
            output->flags |= 1;
        }

        if (channel->flags & 0x10) {
            track = tracks[3];
            angle_record = (const u8 *)track + ((u32)find_signed32_motion_key(track, sample_frame) << 3);
            scalar_key = (const ViewChannelScalarKey *)(angle_record + 0xCU);
            angle = *(const f32 *)(angle_record + 0x10U);
            if (angle < 0.08726647f)
                angle = 0.08726647f;
            if (!(angle <= 3.0543263f))
                angle = 3.0543263f;
            output->angle = angle;

            if ((f32)scalar_key->frame != sample_frame) {
                elapsed = sample_frame - (f32)scalar_key->frame;
                ratio = elapsed / (f32)(s32)((u32)scalar_key[1].frame - (u32)scalar_key->frame);
                next_scalar = scalar_key[1].value;
                angle = output->angle * (1.0f - ratio) + next_scalar * ratio;
                if (angle < 0.08726647f)
                    angle = 0.08726647f;
                if (!(angle <= 3.0543263f))
                    angle = 3.0543263f;
                output->angle = angle;
            }
        }
    }
    output->flags |= 1;
}
