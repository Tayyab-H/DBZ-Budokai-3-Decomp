#include "m2c_prelude.h"
#include "character_animation_state.h"
#include "character_resource_context.h"
#include "character_render_resource_refresh.h"
#include "character_render_component_requests.h"

void release_character_render_slot(void *character_state, s32 slot_index)
{
    u8 *state = (u8 *)character_state;
    uintptr_t index_bytes = (u32)slot_index * 4u;
    u8 *base = (u8 *)(index_bytes + (uintptr_t)character_state);
    CharacterResourceContext *volatile *slot = (CharacterResourceContext *volatile *)(base + 0x1DB8);
    CharacterResourceContext *initial = *(CharacterResourceContext *volatile *)(base + 0x1DB8);
    if (initial != 0) {
        if (*(CharacterResourceContext **)(state + 0xB7C) == initial) {
            select_character_animation_variant(state + 0x650, -1);
            (void)refresh_character_animation_resource_binding(state + 0x650);
        }
        if (*(CharacterResourceContext **)(state + 0x11FC) == *slot) {
            select_character_animation_variant(state + 0xCD0, -1);
            (void)refresh_character_animation_resource_binding(state + 0xCD0);
        }
        release_character_resource_context(*slot);
        *slot = 0;
    }
    release_character_slot_component_request(character_state, slot_index);
}
