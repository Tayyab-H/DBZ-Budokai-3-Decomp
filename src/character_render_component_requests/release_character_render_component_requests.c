#include <stdint.h>
#include "character_animation_state.h"
#include "character_resource_component_binding.h"
#include "character_render_component_requests.h"
#include "character_render_resource_refresh.h"
#include "character_resource_context.h"
#include "render_data_context.h"
extern void release_file_request(void *, int);
extern void release_file_work_reference(void *);
void release_character_slot_component_request(void *, int32_t);

void release_character_render_component_requests(void *character_state)
{
    uint8_t *state = character_state;
    uint32_t *first = (uint32_t *)(state + 0x1ed8);
    uint32_t *second = (uint32_t *)(state + 0x1ef0);
    int32_t index;
    uint8_t *cursor;
    if (first[0] != 0) {
        release_file_work_reference((void *)(uintptr_t)first[5]);
        first[5] = 0;
        first[0] = 0;
        first[1] = 0;
        first[2] = 0;
        first[3] = 0;
        first[4] = 0;
    } else {
        void *request = (void *)(uintptr_t)first[5];
        if (request != 0) {
            release_file_request(request, 0);
            first[5] = 0;
        }
    }
    if (second[0] != 0) {
        release_file_work_reference((void *)(uintptr_t)second[1]);
        second[1] = 0;
        second[0] = 0;
    } else {
        void *request = (void *)(uintptr_t)second[1];
        if (request != 0) {
            release_file_request(request, 0);
            second[1] = 0;
        }
    }
    index = 0;
    for (cursor = state; index < 8; ++index, cursor += 4) {
        if (*(uint32_t *)(cursor + 0x1db8) != 0) {
            if (*(uint32_t *)(state + 0xb7c) == *(uint32_t *)(cursor + 0x1db8)) {
                select_character_animation_variant(state + 0x650, -1);
                refresh_character_animation_resource_binding(state + 0x650);
            }
            if (*(uint32_t *)(state + 0x11fc) == *(uint32_t *)(cursor + 0x1db8)) {
                select_character_animation_variant(state + 0xcd0, -1);
                refresh_character_animation_resource_binding(state + 0xcd0);
            }
            release_character_resource_context((CharacterResourceContext *)(uintptr_t)*(uint32_t *)(cursor + 0x1db8));
            *(uint32_t *)(cursor + 0x1db8) = 0;
        }
        release_character_slot_component_request(character_state, index);
    }
}
