#include "m2c_prelude.h"
#include "character_animation_state.h"
#include "character_resource_context.h"
#include "character_resource_component_binding.h"

extern s32 dispatch_registered_resource_format(u8 *);
extern s32 get_resource_header_entry(u8 *, s32);
extern void release_file_request(void *, s32);
extern void update_character_slot_component_request(void *, s32);

void refresh_character_render_resource_state(void *character_state)
{
    u8 *state = character_state;
    volatile u32 *first;
    volatile u32 *request;
    volatile u32 *second;
    s32 index;
    u8 *cursor;

    request = *(volatile u32 **)(state + 0x1eec);
    first = (volatile u32 *)(state + 0x1ed8);
    second = (volatile u32 *)(state + 0x1ef0);
    if (request != 0) {
        first[5] = request[16];
        first[0] = *(volatile u32 *)(request[16] + 0x50u);
        dispatch_registered_resource_format((u8 *)first[0]);
        request[16] = 0;
        release_file_request((void *)request, 0);
        first[1] = (u32)get_resource_header_entry((u8 *)first[0], 0);
        dispatch_registered_resource_format((u8 *)first[1]);
        first[3] = (u32)get_resource_header_entry((u8 *)first[0], 2);
        dispatch_registered_resource_format((u8 *)first[3]);
        first[4] = (u32)get_resource_header_entry((u8 *)first[0], 3);
    }
    request = (volatile u32 *)second[1];
    if (request != 0) {
        second[1] = request[16];
        second[0] = *(volatile u32 *)(request[16] + 0x50u);
        dispatch_registered_resource_format((u8 *)second[0]);
        request[16] = 0;
        release_file_request((void *)request, 0);
    }
    index = 0;
    cursor = state;
    do {
        CharacterResourceContext *slot;
        update_character_slot_component_request(state, index);
        slot = *(CharacterResourceContext *volatile *)(cursor + 0x1db8);
        if (slot != 0 && *(const volatile u32 *)((const u8 *)slot + 0x24u) == 0) {
            complete_character_resource_context(slot);
            initialize_character_animation_slot_parameter_state(state, index);
            update_character_resource_component_bindings(state, index, 0);
        }
        ++index;
        cursor += 4;
    } while (index < 8);
    index = 0;
    cursor = state;
    do {
        set_character_animation_parent_and_index(cursor + 0x650, state, index);
        ++index;
        cursor += 0x680;
    } while (index < 2);
}
