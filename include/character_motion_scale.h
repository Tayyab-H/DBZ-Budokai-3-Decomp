#ifndef DBZB3_CHARACTER_MOTION_SCALE_H
#define DBZB3_CHARACTER_MOTION_SCALE_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterMotionResetRecord12 {
    uint32_t unknown_00;
    uint32_t unknown_04;
    uint32_t cleared_word_08;
} CharacterMotionResetRecord12;

typedef struct CharacterMotionResetRecord8 {
    uint32_t unknown_00;
    uint32_t cleared_word_04;
} CharacterMotionResetRecord8;

/* Exact observed prefix; remaining words are retained as opaque table data. */
typedef struct CharacterMotionProfile {
    const char *name;
    int8_t count_04;
    int8_t count_05;
    int8_t count_06;
    uint8_t unknown_07;
    CharacterMotionResetRecord12 *records_08;
    CharacterMotionResetRecord8 *records_0c;
    uint32_t unknown_words_10[20];
} CharacterMotionProfile;

typedef struct CharacterMotionScalePair {
    float identity_component;
    float scale_ratio;
} CharacterMotionScalePair;

typedef char CharacterMotionResetRecord12_size_check[
    (sizeof(CharacterMotionResetRecord12) == 0x0c) ? 1 : -1];
typedef char CharacterMotionResetRecord8_size_check[
    (sizeof(CharacterMotionResetRecord8) == 0x08) ? 1 : -1];
typedef char CharacterMotionProfile_counts_offset_check[
    (offsetof(CharacterMotionProfile, count_04) == 0x04) ? 1 : -1];
typedef char CharacterMotionProfile_records_08_offset_check[
    (offsetof(CharacterMotionProfile, records_08) == 0x08) ? 1 : -1];
typedef char CharacterMotionProfile_records_0c_offset_check[
    (offsetof(CharacterMotionProfile, records_0c) == 0x0c) ? 1 : -1];
typedef char CharacterMotionProfile_size_check[
    (sizeof(CharacterMotionProfile) == 0x60) ? 1 : -1];
typedef char CharacterMotionScalePair_size_check[
    (sizeof(CharacterMotionScalePair) == 0x08) ? 1 : -1];

enum {
    CHARACTER_MOTION_PROFILE_COUNT = 0x69,
    CHARACTER_MOTION_SCALE_REFERENCE_COUNT = 0x61,
    CHARACTER_MOTION_SCALE_ROW_CAPACITY = 0x69
};

/*
 * These address-backed declarations keep target symbols centralized while
 * the complete game linker map is still being recovered.
 */
#define g_character_motion_profiles \
    ((const CharacterMotionProfile *)(uintptr_t)0x00447440u)
#define g_character_motion_scale_constants \
    ((const float *)(uintptr_t)0x00469050u)
#define g_character_motion_scale_row_pointers \
    ((CharacterMotionScalePair **)(uintptr_t)0x0049E7B0u)
#define g_character_motion_scale_rows \
    ((CharacterMotionScalePair (*)[CHARACTER_MOTION_SCALE_ROW_CAPACITY]) \
        (uintptr_t)0x0049E960u)
#define g_character_motion_scale_ratio_rows \
    (*(CharacterMotionScalePair ***)(uintptr_t)0x004702E8u)

#define g_character_motion_init_flag_004B41F0 \
    (*(uint32_t *)(uintptr_t)0x004B41F0u)
#define g_character_motion_init_flag_004B41F4 \
    (*(uint32_t *)(uintptr_t)0x004B41F4u)
#define g_character_motion_init_flag_004B41F8 \
    (*(uint32_t *)(uintptr_t)0x004B41F8u)
#define g_character_motion_init_flag_004B41FC \
    (*(uint32_t *)(uintptr_t)0x004B41FCu)
#define g_character_motion_init_flag_004B4200 \
    (*(uint32_t *)(uintptr_t)0x004B4200u)
#define g_character_motion_init_flag_004B4204 \
    (*(uint32_t *)(uintptr_t)0x004B4204u)
#define g_character_motion_init_flag_004B4208 \
    (*(uint32_t *)(uintptr_t)0x004B4208u)

void initialize_character_motion_scale_tables(void);

#endif
