#ifndef DBZ3_CHARACTER_ANIMATION_ACTION_RECORD_H
#define DBZ3_CHARACTER_ANIMATION_ACTION_RECORD_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterAnimationActionRecord {
    int32_t active_action;
    int32_t unknown_04;
    int32_t unknown_08;
    int32_t unknown_0c;
} CharacterAnimationActionRecord;

typedef char CharacterAnimationActionRecord_size_must_be_0x10[
    (sizeof(CharacterAnimationActionRecord) == 0x10u) ? 1 : -1];
typedef char CharacterAnimationActionRecord_tail_offset_must_be_0x0c[
    (offsetof(CharacterAnimationActionRecord, unknown_0c) == 0x0cu) ? 1 : -1];

void reset_character_animation_action_record(void *character_state);

#endif
