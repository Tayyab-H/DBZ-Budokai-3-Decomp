#include "m2c_prelude.h"

typedef struct {
    u8 pad0[0x14];
    f32 magnitude;
    u8 pad18[0x32];
    s16 flags;
    u8 pad4C[4];
} ClipParameters;

void initialize_character_animation_slot_parameter_state(void *character_object, s32 slot_index)
{
    u8 *owner = character_object;
    u8 *state = *(((u8 ***)(owner + 0x1DB8))[slot_index]);
    u8 *resource = *(u8 **)(state + 0x4C);
    s16 index = *(s16 *)(state + 0x18);
    u8 *header = *(u8 **)(resource + 4);
    ClipParameters *records = *(ClipParameters **)(header + 0x14);
    u32 offset = (u32)(index * 0x50);
    u32 address = offset + (u32)records;
    s16 *flags = &((ClipParameters *)address)->flags;
    s16 bits = *flags;
    f32 fourth, first, second, third;

    if ((bits & 1) == 0) {
        *flags = bits | 1;
    }
    offset = (u32)(*(s16 *)(state + 0x1A) * 0x50);
    address = offset + (u32)records;
    flags = &((ClipParameters *)address)->flags;
    bits = *flags;
    if ((bits & 1) == 0) {
        *flags = bits | 1;
    }

    fourth = records[*(s16 *)(state + 0x24)].magnitude;
    fourth = fourth < 0.0f ? -fourth : fourth;
    first = records[*(s16 *)(state + 2)].magnitude;
    first = first < 0.0f ? -first : first;
    second = records[*(s16 *)(state + 4)].magnitude;
    second = second < 0.0f ? -second : second;
    third = records[*(s16 *)(state + 6)].magnitude;
    third = third < 0.0f ? -third : third;
    ((f32 *)(owner + 0x1DD8))[slot_index] =
        (third + (second + (first + fourth))) * 0.5f;
}
