#ifndef DBZ3_CHARACTER_RENDER_CALLBACK_SELECTOR_H
#define DBZ3_CHARACTER_RENDER_CALLBACK_SELECTOR_H

#include <stdint.h>

int64_t select_hyper_render_callback(void *character_state);
int32_t advance_hyper_render_callback_state(void *character_state);
int32_t select_character_render_callback_from_animation_state(
    void *character_state);
int32_t choose_character_render_callback_fallback(void *character_state);
int32_t select_character_render_fallback_action(void *character_state);
int32_t evaluate_character_animation_rule_script(void *character_state);

#endif
