#include "m2c_prelude.h"

typedef struct {
    u8 pad0[4]; s32 index; u16 flags;
} MotionNodeCommand;
typedef struct MotionNode {
    u8 pad0[0x20]; const MotionNodeCommand *command;
    u8 pad24[8]; struct MotionNode *next;
} MotionNode;
typedef struct {
    u8 pad0[0x1c]; const u8 *record_table;
} MotionMetadata;
typedef struct {
    u8 pad0[0x1A0];
    MotionNode *first;
    const MotionMetadata *metadata;
    u8 pad1a8; s8 active;
    u8 pad1aa[3]; s8 selector;
    u8 pad1ae[0x9a]; s32 threshold;
} MotionState;

s32 count_character_animation_selector_matches(s32, s32);
s32 FUN_001e9050(u8 *);

s32 FUN_001db320(u8 *actor)
{
    MotionState *state = (MotionState *)(actor + 0x920);
    f32 phase, delay;
    s32 action;
    MotionNode *node;
    if (*(s8 *)(actor + 0x1FF8) <= 0)
        return 2;
    if (*(f32 *)(actor + 0x1A40) > 0.0f)
        phase = *(f32 *)(actor + 0x17D4);
    else
        phase = *(f32 *)(actor + 0x17D0);
    if (**(s16 **)(actor + 0xBB0) != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        delay = 0.0f;
    else {
        const s8 *table = *(const s8 **)(actor + 0x1CF8);
        delay = (f32)(table[*(s32 *)(actor + 0xBA4) * 20 + 0xDD] * 1000);
    }
    if (!(phase < delay)) {
        action = *(s16 *)(actor + 0xCAC);
        if (action == 9 || (action == 5 && (*(u16 *)(actor + 0xCB2) & 0x40)))
            return 4;
        if (action == 15) {
            s32 previous = *(s16 *)(actor + 0xCAE);
            if ((previous == 5 || previous == 9) &&
                (*(f32 *)(actor + 0xC58) < (f32)state->threshold || state->active > 0))
                return 4;
        }
    }
    action = *(s16 *)(actor + 0xCAC);
    switch (action) {
    case 15:
        break;
    case 0:
    case 2:
    case 3:
    case 31:
    case 32:
    case 1:
    case 26:
        goto low_action;
    default:
        goto idle;
    }
    if (state->selector > 0) goto idle;
    if (state->active <= 0) goto idle;
    for (node = state->first; node != 0; node = node->next) {
        const MotionNodeCommand *command = node->command;
        const s32 *index = &command->index;
        const MotionMetadata *meta;
        s32 type;
        if (!(command->flags & 1)) continue;
        meta = state->metadata;
        type = *(const s16 *)(meta->record_table + (*index * 0x80) + 4);
        if (type == 2 || type == 3) return 6;
    }
    return 4;
low_action:
    if (*(s16 *)(actor + 0x13A4) <= -1) goto query;
    if (*(s8 *)(actor + 0x2010) != 0) goto measure;
    if (*(s8 *)(actor + 0x1FCD) <= 0) goto next_gate;
    if (*(s32 *)(actor + 0x13B0) > 0) return 5;
next_gate:
    if (*(s8 *)(actor + 0x1FCC) > 0 && *(s32 *)(actor + 0x13B0) > 0) return 3;
measure:
    if (*(f32 *)(actor + 0x1778) < 5.0f)
        return 5;
    if (*(f32 *)(actor + 0x1778) < 12.0f)
        return 3;
    goto idle;
query:
    action = FUN_001e9050(actor);
    if (action == 1)
        return 3;
    if (action == 2)
        return 5;
idle:
    return 2;
}
