#ifndef DBZ3_CHARACTER_ANIMATION_EVENT_QUEUE_H
#define DBZ3_CHARACTER_ANIMATION_EVENT_QUEUE_H

#include <stdint.h>

typedef struct CharacterAnimationEventNode CharacterAnimationEventNode;

struct CharacterAnimationEventNode {
    uint8_t reserved_00[0x20];
    void *event_record;                 /* +0x20 */
    int32_t active;                     /* +0x24 */
    CharacterAnimationEventNode *previous; /* +0x28 */
    CharacterAnimationEventNode *next;  /* +0x2C */
};

typedef struct CharacterAnimationEventRecord {
    uint16_t encoded_time;              /* +0x00 */
    int8_t event_type;                  /* +0x02 */
    uint8_t queue_operation;            /* +0x03 */
    uint32_t value;                     /* +0x04 */
    union {
        uint32_t raw;
        struct {
            uint16_t flags;
            uint16_t state;
        } fields;
    } payload;                          /* +0x08 */
    uint8_t reserved_0C[4];             /* record stride is 0x10 */
} CharacterAnimationEventRecord;

typedef struct CharacterAnimationEventGroup {
    uint16_t callback_id;               /* +0x00 */
    int16_t record_count;               /* +0x02 */
    CharacterAnimationEventRecord *records; /* +0x04 */
} CharacterAnimationEventGroup;

typedef struct CharacterAnimationEventQueue {
    uint8_t reserved_000[0x180];
    CharacterAnimationEventNode *free_nodes[8]; /* +0x180 */
    CharacterAnimationEventNode *active_head;   /* +0x1A0 */
    uint8_t reserved_1A4[4];
    int8_t active_count;                /* +0x1A8 */
    int8_t flag_counts[5];              /* +0x1A9: flags 1,4,2,8,0x100 */
    uint8_t event_parameter_bytes[3];   /* +0x1AE..+0x1B0 */
    uint8_t reserved_1B1[3];
    uint32_t event_parameter_1b4;       /* +0x1B4 */
    uint32_t event_parameter_1b8;       /* +0x1B8 */
    uint8_t reserved_1BC[8];
    uint16_t event_group_state_flags;   /* +0x1C4 */
    uint16_t current_event_flags;       /* +0x1C6 */
    int16_t event_parameter_count_1c8;
    int16_t event_parameter_list_1ca[7];
    int16_t event_parameter_count_1d8;
    int16_t event_parameter_value_1da;
    int16_t event_parameter_count_1dc;
    int16_t event_parameter_list_1de[7];
    int16_t event_parameter_count_1ec;
    int16_t event_parameter_list_1ee[7];
    int16_t event_parameter_count_1fc;
    int16_t event_parameter_list_1fe[7];
    int32_t event_parameter_count_20c;
    uint32_t event_parameter_list_210[7];
    int16_t event_parameter_count_22c;
    int16_t event_parameter_list_22e[7];
    int16_t event_parameter_count_23c;
    int16_t event_parameter_value_23e;
    int16_t event_parameter_count_240;
    int16_t event_parameter_value_242;
    float event_parameter_scalar_244;
    int32_t initial_event_id_248;
} CharacterAnimationEventQueue;

CharacterAnimationEventNode *find_character_animation_event_node_by_flags(
    CharacterAnimationEventNode *node, uint16_t required_flags);
CharacterAnimationEventNode *find_character_animation_event_node_by_flags_thunk(
    CharacterAnimationEventNode *node, uint16_t required_flags);
void remove_character_animation_event_by_type(
    CharacterAnimationEventQueue *queue, int8_t event_type);
void enqueue_character_animation_event(
    CharacterAnimationEventQueue *queue,
    CharacterAnimationEventRecord *event_record);
void dispatch_character_animation_events_between_times(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void dispatch_character_animation_callback_for_event_id(
    float next_time, void *event_record_state,
    const void *animation_context, uint32_t callback_id);
void apply_character_animation_event_state_changes(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void update_character_animation_event_state_bit_20(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void update_character_animation_event_state_bit_40(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void store_character_animation_event_word_1b8(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void store_character_animation_event_word_1b4(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void update_character_animation_event_byte_parameter_slot(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);
void append_character_animation_event_parameters(
    float previous_time, float next_time,
    const CharacterAnimationEventGroup *event_group);

#endif
