#include "common.h"

typedef union {
    u128 alignment;
    f32 v[4];
    u32 words[4];
} ChannelVector;

typedef struct {
    s32 header[2];
    s32 count;
} ChannelTrack;

typedef struct {
    s32 time;
    f32 x, y, z;
} ChannelKey;

typedef struct {
    s32 time;
    f32 x, y;
} ChannelPairKey;

typedef struct {
    u32 flags;
    s32 metadata;
    s32 frame_count;
} ChannelDescriptor;

typedef struct {
    ChannelVector sampled, companion, color;
    u16 ready, flags;
    f32 pair[2];
} ChannelSample;

extern s32 find_transform_channel_key(const ChannelTrack *, f32);

void sample_transform_channel_type9_or_29(ChannelSample *result,
                                         const ChannelDescriptor *descriptor,
                                         const ChannelTrack *const *tracks,
                                         f32 frame)
{
    ChannelVector next_value, endpoint_position, endpoint_color, current_position;
    const ChannelTrack *track;
    const ChannelKey *key, *next;
    const ChannelPairKey *pair, *next_pair;
    f32 ratio;
    f32 luma;

    result->flags &= 0xFFCF;
    if ((f32)(descriptor->frame_count - 1) <= frame) {
        track = tracks[0];
        key = (const ChannelKey *)((const u8 *)track + (track->count - 1) * (s32)sizeof(ChannelKey) + 0xC);
        {
            f32 x,y,z;
            z = key->z;
            y = key->y;
            x = key->x;
            endpoint_position.v[0] = x;
            endpoint_position.v[1] = y;
            endpoint_position.v[2] = z;
        }
        endpoint_position.words[3] = 0x3F800000u;
        {
            const f32 *source = endpoint_position.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(result)
            }
        }

        track = tracks[1];
        key = (const ChannelKey *)((const u8 *)track + (track->count - 1) * (s32)sizeof(ChannelKey) + 0xC);
        luma = 0.114f * key->z + (0.299f * key->x + 0.587f * key->y);
        {
            f32 x,y,z;
            z = key->z;
            y = key->y;
            x = key->x;
            endpoint_color.v[0] = x;
            endpoint_color.v[1] = y;
            endpoint_color.v[2] = z;
        }
        endpoint_color.v[3] = 1.0f;
        endpoint_color.v[3] = luma;
        {
            f32 *dest = result->color.v;
            const f32 *source = endpoint_color.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(dest)
            }
        }
        if (descriptor->flags & 0x20) {
            track = tracks[2];
            pair = (const ChannelPairKey *)((const u8 *)track + (track->count - 1) * (s32)sizeof(ChannelPairKey) + 0xC);
            {
                f32 pair_x, pair_y;
                pair_y = pair->y;
                pair_x = pair->x;
                result->pair[0] = pair_x;
                result->pair[1] = pair_y;
            }
            result->flags &= 0xFFCF;
            result->flags |= 0x10;
        }
    } else {
        track = tracks[0];
        {
            u32 row_offset;
            u32 row_address;
            row_offset = (u32)find_transform_channel_key(track, frame) * sizeof(ChannelKey);
            row_address = (u32)track + row_offset;
            key = (const ChannelKey *)(row_address + 0xCu);
        }
        {
            f32 x,y,z;
            z = key->z;
            y = key->y;
            x = key->x;
            current_position.v[0] = x;
            current_position.v[1] = y;
            current_position.v[2] = z;
        }
        current_position.v[3] = 1.0f;
        {
            const f32 *source = current_position.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(result)
            }
        }
        if ((f32)key->time != frame) {
            next = key + 1;
            ratio = (frame - (f32)key->time) / (f32)(next->time - key->time);
            next_value.v[0] = next->x;
            next_value.v[1] = next->y;
            next_value.v[2] = next->z;
            next_value.v[3] = 1.0f;
            {
                f32 *dest = result->companion.v;
                const f32 *previous = result->companion.v;
                const f32 *source = next_value.v;
                s32 bits;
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

        track = tracks[1];
        {
            u32 row_offset;
            u32 row_address;
            row_offset = (u32)find_transform_channel_key(track, frame) * sizeof(ChannelKey);
            row_address = (u32)track + row_offset;
            key = (const ChannelKey *)(row_address + 0xCu);
        }
        result->color.v[0] = key->x;
        result->color.v[1] = key->y;
        result->color.v[2] = key->z;
        result->color.words[3] = 0x3F800000u;
        if ((f32)key->time != frame) {
            next = key + 1;
            ratio = (frame - (f32)key->time) / (f32)(next->time - key->time);
            next_value.v[0] = next->x;
            next_value.v[1] = next->y;
            next_value.v[2] = next->z;
            next_value.v[3] = 1.0f;
            {
                f32 *dest = result->color.v;
                const f32 *previous = result->color.v;
                const f32 *source = next_value.v;
                s32 bits;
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
        result->color.v[3] = 0.114f * result->color.v[2] +
            (0.299f * result->color.v[0] + 0.587f * result->color.v[1]);
        if (descriptor->flags & 0x20) {
            track = tracks[2];
            pair = (const ChannelPairKey *)((const u8 *)track + (track->count - 1) * (s32)sizeof(ChannelPairKey) + 0xC);
            if ((f32)pair->time != frame) {
                f32 sample_x, sample_y;
                next_pair = pair + 1;
                ratio = (frame - (f32)pair->time) / (f32)(next_pair->time - pair->time);
                sample_y = pair->y * (1.0f - ratio) + next_pair->y * ratio;
                sample_x = pair->x * (1.0f - ratio) + next_pair->x * ratio;
                result->pair[0] = sample_x;
                result->pair[1] = sample_y;
            }
            result->flags &= 0xFFCF;
            result->flags |= 0x10;
        }
    }
    result->ready = 1;
}
