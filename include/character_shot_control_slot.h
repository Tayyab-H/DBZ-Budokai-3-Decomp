#ifndef DBZ3_CHARACTER_SHOT_CONTROL_SLOT_H
#define DBZ3_CHARACTER_SHOT_CONTROL_SLOT_H

#include <stddef.h>
#include <stdint.h>

/* One of sixteen 0x50-byte shot-control records embedded in a character
 * state. Fields used by the allocator and its caller are named; all other
 * bytes remain opaque. */
typedef struct CharacterShotControlSlot {
    float position_00[4];
    float direction_10[4];
    float character_position_20[4];
    float normalized_direction_30[4];
    uint32_t task_pointer_40;
    float candidate_distance_44;
    int16_t active_48;
    int16_t selector_4a;
    int8_t candidate_index_4c;
    int8_t mode_4d;
    int8_t character_code_4e;
    int8_t render_character_id_4f;
} CharacterShotControlSlot;

typedef char CharacterShotControlSlot_size_check[
    (sizeof(CharacterShotControlSlot) == 0x50u) ? 1 : -1];
typedef char CharacterShotControlSlot_task_offset_check[
    (offsetof(CharacterShotControlSlot, task_pointer_40) == 0x40u) ? 1 : -1];
typedef char CharacterShotControlSlot_distance_offset_check[
    (offsetof(CharacterShotControlSlot, candidate_distance_44) == 0x44u)
        ? 1 : -1];
typedef char CharacterShotControlSlot_active_offset_check[
    (offsetof(CharacterShotControlSlot, active_48) == 0x48u) ? 1 : -1];
typedef char CharacterShotControlSlot_candidate_index_offset_check[
    (offsetof(CharacterShotControlSlot, candidate_index_4c) == 0x4cu) ? 1 : -1];
typedef char CharacterShotControlSlot_mode_offset_check[
    (offsetof(CharacterShotControlSlot, mode_4d) == 0x4du) ? 1 : -1];
typedef char CharacterShotControlSlot_character_code_offset_check[
    (offsetof(CharacterShotControlSlot, character_code_4e) == 0x4eu) ? 1 : -1];
typedef char CharacterShotControlSlot_render_character_offset_check[
    (offsetof(CharacterShotControlSlot, render_character_id_4f) == 0x4fu)
        ? 1 : -1];
#define CHARACTER_SHOT_CONTROL_TABLE_OFFSET 0x150u

#define DBZ3_RESET_SHOT_CONTROL_SLOT(base, record_offset)                    \
    *(volatile int16_t *)(void *)(                                           \
        (base) + CHARACTER_SHOT_CONTROL_TABLE_OFFSET + (record_offset) +     \
        offsetof(CharacterShotControlSlot, active_48)) = 0;                   \
    *(volatile uint32_t *)(void *)(                                          \
        (base) + CHARACTER_SHOT_CONTROL_TABLE_OFFSET + (record_offset) +     \
        offsetof(CharacterShotControlSlot, task_pointer_40)) = 0

/* Returns the initialized slot, or null when all sixteen entries are busy. */
CharacterShotControlSlot *allocate_character_shot_control_slot(
    void *character_state);

#endif
