#include "character_audio_resource_request.h"
#include "character_animation_action_record.h"
#include "character_animation_state.h"
#include "render_data_context.h"
#include <stdint.h>
extern uint32_t advance_pseudorandom_state(int32_t);
extern void FUN_00144430(int32_t *);
extern void FUN_001e9b00(float, float, int32_t, int32_t, int32_t, int32_t *);
void reset_character_audio_resource_request_state(CharacterAudioResourceRequestRecord *);
void dispatch_character_animation_action(void *character_state, int32_t action_id)
{
    uint8_t *state = (uint8_t *)character_state;
    const uint8_t *record;
    int32_t active_selection;
    const CharacterAnimationActionMapEntry *entry;
    int32_t action_class;
    int32_t current_action;
    volatile uint8_t *render_base;
    int render_idle;
    int32_t *active_action;
    if (action_id >= 2000) action_id -= 2000;
    else if (action_id >= 1000) return;
    if (action_id == 400) return;
    if (action_id >= 600) {
        if (advance_pseudorandom_state(32) % 100u + 1u > 60u) return;
        action_id -= 600;
    } else if (action_id >= 300) {
        if (advance_pseudorandom_state(32) % 100u + 1u > 30u) return;
        action_id -= 300;
    } else if (action_id >= 100) {
        record = *(uint8_t **)(state + 0x1cf8) + (action_id - 100) * 4 + 0x2c;
        if (*(const int8_t *)(record + 3) < 100) {
            if (advance_pseudorandom_state(32) % 100u + 1u > (uint32_t)*(const int8_t *)(record + 3)) return;
        }
        action_id = *(const int16_t *)record + advance_pseudorandom_state(32) % (uint32_t)*(const int8_t *)(record + 2);
    }
    render_base = g_render_data_base;
    render_idle = !*(int16_t *)(render_base + 0x8944);
    if (render_idle) {
        reset_character_audio_resource_request_state((CharacterAudioResourceRequestRecord *)(render_base + (*(int32_t *)(state + 0x1350) + 3) * 32 + 0x5c4));
    }
    active_action = (int32_t *)(state + 0x1a70);
    if (*active_action >= 0) {
        FUN_00144430(active_action);
        *active_action = -1;
    }
    reset_character_animation_track_selection(state + 0x650);
    select_character_animation_track(state + 0x650, action_id, 1);
    entry = g_character_animation_action_map_004693c0;
    current_action = *(int32_t *)(state + 0x1cfc);
    active_selection = *(int32_t *)(state + 0xba4);
    while (entry->action_id != -1) {
        if (current_action == entry->action_id && active_selection >= entry->minimum_character_selection) {
            action_class = entry->action_class;
            goto found;
        }
        ++entry;
    }
    action_class = 0;
found:
    switch (action_class) {
    case 2: if (current_action == 0x4c) break;
    case 1: action_id += 0x37; break;
    }
    current_action = *(int32_t *)(state + 0x1350);
    FUN_001e9b00(0.0f, 1.0f, current_action + 2, action_id, 0, (int32_t *)(state + 0x1a70));
}
