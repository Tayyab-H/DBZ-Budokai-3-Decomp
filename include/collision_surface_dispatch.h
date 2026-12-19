#ifndef DBZ3_COLLISION_SURFACE_DISPATCH_H
#define DBZ3_COLLISION_SURFACE_DISPATCH_H

#include <stdint.h>

typedef struct CollisionSurfaceEvent {
    float context_position[4];
    float context_delta[4];
    uint32_t surface_reference;
    uint32_t owner_address;
    uint32_t selector;
    uint16_t context_key;
    uint16_t unknown_2E;
} CollisionSurfaceEvent;

void *set_collision_scene_event_ids(int16_t event_count,
                                    const int16_t *event_ids,
                                    int32_t scene_index);
void clear_collision_state_bit_6(void);
void set_collision_state_bit_6(void);
void clear_collision_state_bit_4(void);
void apply_collision_scene_action(int32_t scene_index, int32_t action_code);
void dispatch_collision_event_ordinal(int32_t scene_index,
                                      int32_t event_ordinal,
                                      CollisionSurfaceEvent *event);
uint32_t collision_dispatch_flag_8(void);
void clear_collision_dispatch_flag_8(void);
void clear_collision_state_bit_2(void);
uint32_t collision_state_bit_1(void);
void clear_collision_dispatch_pending(void);
void set_collision_state_bit_1(void);
void clear_collision_state_bit_0(void);
void set_collision_state_bit_0(void);
void set_collision_state_word_51cd7e(uint16_t value);
uint32_t get_collision_state_word_51cd10(void);
uint32_t touch_collision_resource_key_7f(void);
uint32_t get_collision_mode_dependent_scene_value(void);
void dispatch_collision_event_slot(int32_t scene_index,
                                   int32_t event_slot,
                                   CollisionSurfaceEvent *event,
                                   void *event_payload,
                                   uint32_t flags,
                                   uint32_t inherited_s4);
void dispatch_collision_action_sequence(CollisionSurfaceEvent *event,
                                        int32_t count_minus_one,
                                        uint32_t mode);
int32_t dispatch_collision_surface_event(int32_t group_id,
                                         CollisionSurfaceEvent *event,
                                         int32_t *result_index);

#endif
