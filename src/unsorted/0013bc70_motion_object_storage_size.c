#include "m2c_prelude.h"
typedef struct { u8 prefix[0x10]; volatile u32 count; } MotionStorage;
u32 motion_object_storage_size(void *motion_descriptor, u32 options)
{
    const MotionStorage *descriptor = (const MotionStorage *)motion_descriptor;
    u32 size = 0x24B0u;
    u32 count = descriptor->count;
    u32 condition;
    s32 multiplier;
    size += descriptor->count << 6;
    condition = options & 2u;
    multiplier = condition ? 2 : 1;
    size += (count << 7) * multiplier;
    condition = options & 1u;
    multiplier = condition ? 2 : 1;
    size += (count << 6) * multiplier;
    if (options & 4) {
        size += descriptor->count << 6;
        size += descriptor->count << 6;
    }
    return size;
}
