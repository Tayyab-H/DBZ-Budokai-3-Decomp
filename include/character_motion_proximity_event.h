#ifndef DBZ3_CHARACTER_MOTION_PROXIMITY_EVENT_H
#define DBZ3_CHARACTER_MOTION_PROXIMITY_EVENT_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterMotionProximityEvent {
    float x;
    float y;
    float z;
    float w;
    float direction_point_10[4];
    float radius;                  /* +0x20 */
    int32_t event_type;            /* +0x24 */
    int32_t (*callback)(void *, int32_t, int32_t); /* +0x28 */
    void *callback_argument;       /* +0x2C */
    int16_t selector_at_30;        /* +0x30, meaning provisional */
    uint8_t reserved_32_33[2];
    int8_t character_code_34;      /* +0x34, used by shot filtering */
    int8_t owner_id;               /* +0x35 */
    int16_t selector_at_36;        /* +0x36, meaning provisional */
    uint32_t flags;                /* +0x38 */
    struct CharacterMotionProximityEvent *next; /* +0x3C */
} CharacterMotionProximityEvent;

typedef char CharacterMotionProximityEvent_size_check[
    (sizeof(CharacterMotionProximityEvent) == 0x40u) ? 1 : -1];
typedef char CharacterMotionProximityEvent_direction_offset_check[
    (offsetof(CharacterMotionProximityEvent, direction_point_10) == 0x10u)
        ? 1 : -1];
typedef char CharacterMotionProximityEvent_character_code_offset_check[
    (offsetof(CharacterMotionProximityEvent, character_code_34) == 0x34u)
        ? 1 : -1];

#endif
