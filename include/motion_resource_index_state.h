#ifndef DBZ3_MOTION_RESOURCE_INDEX_STATE_H
#define DBZ3_MOTION_RESOURCE_INDEX_STATE_H

#include <stddef.h>
#include <stdint.h>

/* Target-layout view shared by the character cache and animation sampler. */
typedef struct MotionResourceIndexState {
    uint32_t motion_object_address;        /* +0x00; target EE pointer */
    int32_t group_index;                   /* +0x04 */
    int32_t group_record_count_div_6;      /* +0x08 */
    uint32_t group_addresses[16];         /* +0x0c; indexed by group - 1 */
    int8_t previous_sample_selector;       /* +0x4c */
    int8_t current_sample_selector;        /* +0x4d */
    int8_t previous_sample_value;          /* +0x4e */
    int8_t current_sample_value;           /* +0x4f */
    int32_t cached_key_index;              /* +0x50 */
    float previous_sample_time;            /* +0x54 */
    int32_t packed_group_track_selector;   /* +0x58 */
    float current_sample_time;             /* +0x5c */
} MotionResourceIndexState;

typedef char MotionResourceIndexState_size_must_be_60[
    (sizeof(MotionResourceIndexState) == 0x60) ? 1 : -1];
typedef char MotionResourceIndexState_selector_history_must_be_at_4c[
    (offsetof(MotionResourceIndexState, previous_sample_selector) == 0x4c)
        ? 1 : -1];
typedef char MotionResourceIndexState_group_addresses_must_be_at_0c[
    (offsetof(MotionResourceIndexState, group_addresses) == 0x0c) ? 1 : -1];
typedef char MotionResourceIndexState_cached_key_must_be_at_50[
    (offsetof(MotionResourceIndexState, cached_key_index) == 0x50) ? 1 : -1];
typedef char MotionResourceIndexState_current_time_must_be_at_5c[
    (offsetof(MotionResourceIndexState, current_sample_time) == 0x5c)
        ? 1 : -1];

#endif
