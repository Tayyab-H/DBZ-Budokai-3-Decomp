#include <stdint.h>
#include "character_animation_controller_state.h"
#include "character_animation_state.h"
#include "character_animation_timed_random_gate.h"
#include "character_script_runtime.h"
extern uint32_t advance_pseudorandom_state(int32_t);
extern CharacterAnimationControllerState D_0058BBB0[];
int32_t update_character_animation_timed_random_gate(void *character_state)
{
 const uint8_t *character = character_state;
 const uint8_t *linked_character = *(const uint8_t * const *)(character + 0x1354);
 CharacterAnimationControllerState *row = &D_0058BBB0[*(const int32_t *)(character + 0x1350)];
 const CharacterAnimationControllerState *linked_row = &D_0058BBB0[*(const int32_t *)(linked_character + 0x1350)];
 const uint8_t *descriptor = (const uint8_t *)(uintptr_t)row->animation_descriptor_08;
 int32_t result = 0;
 int32_t probability_value = *(const uint16_t *)(descriptor + 0x12c);
 int32_t probability_scale = 0x100;
 CharacterScriptRuntimeContext *runtime_context = g_character_script_runtime_context_pointer_00470570;
 if (row->timer_b0 > 0.0f) {
   row->timer_b0 -= runtime_context->frame_delta;
   if (row->timer_b0 <= 0.0f) result = 1;
 } else if (*(const int8_t *)((const uint8_t *)row + 0xaa)) {
   if (is_phase_in_window_centered_at_180(*(const int32_t *)(character + 0x17ac), 180.0f))
     probability_scale >>= 2;
   else if (linked_row->rate_scale_a4)
     probability_scale >>= 2;
   if (*(const int32_t *)(linked_character + 0x17a0) &&
       *(const int32_t *)(linked_character + 0x1758) != *(const int32_t *)(linked_character + 0x175c))
     probability_scale <<= 3;
   probability_scale = (((probability_value * probability_scale) >> 8) * 100) >> 8;
   if ((advance_pseudorandom_state(0x20) / 10u) % 100u < (uint32_t)probability_scale)
     row->timer_b0 = (float)((advance_pseudorandom_state(0x20) / 10u) % 5u);
 }
 return result;
}
