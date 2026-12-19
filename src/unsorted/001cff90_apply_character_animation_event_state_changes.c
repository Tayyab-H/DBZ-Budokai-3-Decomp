#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u16 time;
    u8 pad02[2];
    s16 set_flags;
    u8 pad06[2];
    u32 clear_flags;
    u32 opaque_0C;
} AnimationEventChange;

typedef struct {
    s16 tag;
    s16 count;
    const AnimationEventChange *changes;
} AnimationEventGroup;

typedef struct {
    u8 pad00[0x1C4];
    s16 group_flags;
} AnimationEventState;

extern AnimationEventState *volatile D_00470588;
typedef char EventLayout[(sizeof(AnimationEventChange)==0x10 && offsetof(AnimationEventGroup,changes)==4 && offsetof(AnimationEventState,group_flags)==0x1C4) ? 1 : -1];

void apply_character_animation_event_state_changes(f32 previous, f32 next,
                                                   const AnimationEventGroup *group)
{
    s32 index = 0;
    s16 count = group->count;
    while (index < count && (f32)(u32)group->changes[index].time <= previous) {
        ++index;
    }
    if (index < count) {
        while (index < group->count && (f32)(u32)group->changes[index].time <= next) {
            const AnimationEventChange *change = &group->changes[index];
            D_00470588->group_flags |= change->set_flags;
            D_00470588->group_flags &= (s16)~(group->changes[index].clear_flags & 0x1Fu);
            ++index;
        }
    }
}
