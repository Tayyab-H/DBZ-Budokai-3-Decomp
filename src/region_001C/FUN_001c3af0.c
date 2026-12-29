#include "m2c_prelude.h"

typedef struct {
    u8 before[0xD];
    s8 timing;
    u8 after[6];
} TimingEntry;
extern s32 FUN_0021c660(s32);
extern s32 count_character_animation_selector_matches(s32, s32);
extern void *memset_001258f8(void *, s32, u32);
extern s32 D_00495B60[];

#define S32_AT(ptr, offset) (*(s32 *)((u8 *)(ptr) + (offset)))
#define S16_AT(ptr, offset) (*(s16 *)((u8 *)(ptr) + (offset)))
#define F32_AT(ptr, offset) (*(f32 *)((u8 *)(ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(u8 **)((u8 *)(ptr) + (offset)))

typedef struct {
    u8 pad00[0xBA4];
    s32 descriptor_index;
    u8 padba8[8];
    const s16 *selection_enabled;
    u8 padbb4[0x79C];
    s32 character_index;
    u8 pad1354[0x0C];
    u8 ring[0x460];
    f32 offset_y;
    f32 offset_x;
    u8 pad17c8[8];
    f32 ordinary_depth;
    f32 active_depth;
    u8 pad17d8[0x14];
    s32 context_word;
    u8 pad17f0[0xA4];
    s32 slot_offset;
    u8 pad1898[0x1A8];
    f32 scale;
    u8 pad1a44[4];
    s32 scale_mode;
    u8 pad1a4c[0x2A8];
    u8 *slot_info;
    u8 *descriptors;
} CharacterMotionState;

void FUN_001c3af0(CharacterMotionState *character)
{
    u8 *ring = character->ring;
    u8 *output = (u8 *)(u32)FUN_0021c660(character->character_index);
    f32 value;
    s32 from, end;

    S32_AT(output, 0x4) = (s32)character->offset_x;
    S32_AT(output, 0x8) = (s32)character->offset_y;
    S32_AT(output, 0xC) = (s32)character->active_depth;
    if (character->scale > 0.0f) {
        value = character->active_depth;
    } else {
        value = character->ordinary_depth;
    }
    S32_AT(output, 0x10) = (s32)value;
    if (*character->selection_enabled != 0 &&
        count_character_animation_selector_matches(0, 0x1B) > 0) {
        value = 0.0f;
    } else {
        s32 current = character->descriptor_index;
        u8 *descriptor = character->descriptors;
        value = (f32)(((TimingEntry *)(descriptor + 0xD0))[current].timing * 1000);
    }
    S32_AT(output, 0x14) = (s32)value;
    S32_AT(output, 0x18) = character->context_word;
    S16_AT(output, 0x3E) = S16_AT(ring, 0x44);
    S16_AT(output, 0x40) = (s16)((u32)S16_AT(character->slot_info, 0x1E) - (u32)character->slot_offset);
    S16_AT(output, 0x42) = (s16)D_00495B60[character->character_index];
    if (character->scale_mode >= 0) {
        S32_AT(output, 0xE8) = 1;
        F32_AT(output, 0xEC) = character->scale;
        F32_AT(output, 0xF0) = 1800.0f;
    } else {
        S32_AT(output, 0xE8) = 0;
    }

    from = S32_AT(ring, 0x400);
    end = S32_AT(ring, 0x3F8);
    memset_001258f8(output + 0x46, 0, 0x40);
    memset_001258f8(output + 0x86, 0, 0x40);
    if (from != end) {
        do {
            u8 **entry = (u8 **)(ring + from * 16 + 0x204);
            u8 *item = *entry;
            if (item != 0) {
                S16_AT(output, 0x46) = S16_AT(item, 0);
                S16_AT(output, 0x86) = S16_AT(*entry, 2);
            } else {
                S16_AT(output, 0x46) = 0;
                S16_AT(output, 0x86) = 0;
            }
            from = (s32)(((u32)from + 1u) & 31u);
            output += 2;
        } while (from != end);
    }
}
