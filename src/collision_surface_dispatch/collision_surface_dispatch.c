#include "collision_surface_dispatch.h"

#include "collision_surface_groups.h"

#include <stdint.h>
#include <string.h>

extern void FUN_001f9b60(int32_t scene_index,
                         int32_t event_ordinal,
                         CollisionSurfaceEvent *event);
extern void FUN_00209280(uint32_t mask, uint32_t enabled);
extern void FUN_00209450(uint32_t mask, uint32_t enabled);
extern void FUN_002cf6e0(int32_t scene_index, int32_t action_code);
extern void FUN_002cf750(void);
extern void FUN_001f3ec0(void);
extern void FUN_001e9b00(int32_t int_arg0, int32_t int_arg1,
                          int32_t int_arg2, int32_t int_arg3,
                          float float_arg0, float float_arg1);
extern uint32_t FUN_001a50f0(uint32_t resource_context, uint32_t resource_key);
extern uint32_t FUN_001ffba0(float x, float z);
extern uint32_t FUN_00209540(uint32_t resource, uint32_t mask, uint32_t arg2);
extern void FUN_00209b50(uint32_t resource, CollisionSurfaceEvent *event,
                         uint32_t arg2);

extern uint32_t read_collision_word(uint32_t address);


extern int32_t read_collision_sword(uint32_t address);


extern int32_t read_collision_half(uint32_t address);


extern uint32_t collision_group_address(int32_t group_id);


extern uint32_t collision_group_flags_address(uint32_t model_index,
                                              uint32_t element_index);


extern int collision_group_has_dispatch_flag(int32_t group_id, uint32_t flag);


/* Unmatched historical candidate for 0x001F9CD0. Keep its six-argument hypothesis separate from the accepted five-argument dispatch. */
void dispatch_collision_event_slot_legacy_candidate(int32_t scene_index,
                                   int32_t event_slot,
                                   CollisionSurfaceEvent *event,
                                   void *event_payload,
                                   uint32_t flags,
                                   uint32_t inherited_s4);


/* Target 0x001F9840. Each scene owns a 16-byte slot in the short-ID table. */
void *set_collision_scene_event_ids(int16_t event_count,
                                    const int16_t *event_ids,
                                    int32_t scene_index);


/* Target 0x001F9880. */
void clear_collision_state_bit_6(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~0x40u;
}

/* Target 0x001F98A0. */
void set_collision_state_bit_6(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~0x40u;
    *state |= 0x40u;
}

/* Target 0x001F98D0. */
void clear_collision_state_bit_4(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~0x10u;
}

/* Target 0x001F9B60. The caller's event ordinal arrives in $a1. */
void dispatch_collision_event_ordinal(int32_t scene_index,
                                      int32_t event_ordinal,
                                      CollisionSurfaceEvent *event);


/* Target 0x001F9BB0. action_code is an explicit second register argument. */
void apply_collision_scene_action(int32_t scene_index, int32_t action_code);


/* Target 0x001FD300. The event record and dispatch table are only partly named. */
void dispatch_collision_action_sequence(CollisionSurfaceEvent *event,
                                        int32_t count_minus_one,
                                        uint32_t mode);


/* Target 0x001F98F0. The value is a mask, not a normalized boolean. */
uint32_t collision_dispatch_flag_8(void)
{
    return (*(volatile uint32_t *)(uintptr_t)0x0051CD2Cu) & 8u;
}

/* Target 0x001F9920. */
void clear_collision_state_bit_2(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~4u;
}

/* Target 0x001F9940. Returns the raw mask, not a normalized boolean. */
uint32_t collision_state_bit_1(void)
{
    return (*(volatile uint32_t *)(uintptr_t)0x0051CD2Cu) & 2u;
}

/* Target 0x001F9900. */
void clear_collision_dispatch_flag_8(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~8u;
}

/* Target 0x001F9950. */
void clear_collision_dispatch_pending(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~2u;
}

/* Target 0x001F9970. */
void set_collision_state_bit_1(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~2u;
    *state |= 2u;
}

/* Target 0x001F99A0. */
void clear_collision_state_bit_0(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~1u;
}

/* Target 0x001F99C0. */
void set_collision_state_bit_0(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(uintptr_t)0x0051CD2Cu;
    *state &= ~1u;
    *state |= 1u;
}

/* Target 0x001F99F0. */
void set_collision_state_word_51cd7e(uint16_t value)
{
    *(volatile uint16_t *)(uintptr_t)0x0051CD7Eu = value;
}

/* Target 0x001F9A00. */
uint32_t get_collision_state_word_51cd10(void)
{
    return *(volatile uint32_t *)(uintptr_t)0x0051CD10u;
}

/* Target 0x001F9A10 is a tail-call wrapper; forward the lookup result. */
uint32_t touch_collision_resource_key_7f(void)
{
    return FUN_001a50f0(*(volatile uint32_t *)(uintptr_t)0x0051CD0Cu, 0x7Fu);
}

/* Target 0x001F9A20. Bit zero selects resource lookup or the scene state table. */
uint32_t get_collision_mode_dependent_scene_value(void);

/* Target 0x001FD520. The third argument selects the query-result branch. */
int32_t dispatch_collision_surface_event(int32_t group_id,
                                         CollisionSurfaceEvent *event,
                                         int32_t *result_index);

