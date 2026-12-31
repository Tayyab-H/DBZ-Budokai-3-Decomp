#include "m2c_prelude.h"

typedef struct {
    s16 action;
    u8 pad02[4];
    s8 type;
    u8 pad07[13];
} ActorActionSlot;

typedef struct {
    u8 pad00[0xE];
    u8 current_mask;
    u8 distance;
    u8 pad10[0x18];
} ActorActionMetadata;

extern ActorActionMetadata D_004E0660[];
extern s32 apply_character_animation_distance_delta(u8 *, s32, f32);

s32 FUN_001e1e80(u8 *actor)
{
    s32 current;
    s32 slot;
    u8 *current_entry;
    s32 type;
    s32 offset;
    u32 new_var2;

    current = *(s32 *)(actor + 0xBA4);
    current_entry = *(u8 **)(actor + 0x1CF8);
    offset = (u32)current * 20u;
    current_entry = (u8 *)((u32)offset + (u32)current_entry);
    if (*(s8 *)(current_entry + 0xDA) == 6)
        return 0;
    slot = current + 1;
    if (slot >= 8)
        return 0;
    type = *(s8 *)(current_entry + 0xEE);
    if (type == 0)
        return 0;
    if (type == 8)
        return 0;

    if (slot < 8) {
        offset = slot * sizeof(ActorActionSlot);
        do {
            ActorActionMetadata *action;
            u8 *records = *(u8 **)(actor + 0x1CF8);
            s8 valid = *(s8 *)(actor + 0x1FDC + slot);
            const ActorActionSlot *entry = (const ActorActionSlot *)(records + offset + 0xD4);
            if (valid == 0) {
                --slot;
                break;
            }
            action = &D_004E0660[entry->action];
            new_var2 = (double) 31u;
            new_var2 = *((u32 *) (actor + 0xBA4));
            if (((&D_004E0660[entry->action])->current_mask & ((u8) (1u << (new_var2 & new_var2)))) == 0)
            {
                --slot;
                break;
            }
            if (apply_character_animation_distance_delta(actor, 2, (f32)(action->distance * 100)) == 0) {
                --slot;
                break;
            }
            if (entry->type == 6)
                break;
            type = entry[1].type;
            if (type == 0 || type == 7 || type == 8 || slot == 7)
                break;
            ++slot;
            offset += sizeof(ActorActionSlot);
        } while (slot < 8);
    }
    {
        u8 *transition = *(u8 **)(actor + 0x1CF4);
        s32 upper = *(s16 *)(transition + 0x18);
        if (upper < slot)
            slot = upper;
    }
    slot = *(s32 *)(actor + 0xBA4) < slot ? slot : 0;
    return slot;
}
