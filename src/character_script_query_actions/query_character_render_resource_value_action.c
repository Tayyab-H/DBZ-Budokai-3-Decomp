#include "character_script_query_actions.h"
#include "character_animation_selector_count.h"
#include "character_script_runtime.h"

/* Target 0x001CE110. Select the current character's render-resource value;
 * a special metadata selector may suppress its signed-byte fallback. */
uint32_t query_character_render_resource_value_action(
    uint64_t unused_action_state, ScriptVmContext *context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        context->registers[0][11];
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->
            state_by_controller[arguments[0]];
    typedef struct { uint8_t reserved[0x2c]; int32_t value; } ResourceValue;
    const ResourceValue *resource = *(const ResourceValue **)(character_state + 0x1cf4u);
    int32_t selected_value = resource->value;
    float result;

    (void)unused_action_state;
    if (selected_value != -1) {
        result = (float)selected_value;
    } else {
        int16_t *mode_gate = (int16_t *)(uintptr_t)
            *(uint32_t *)(void *)(character_state + 0xbb0u);

        if (*mode_gate != 0 &&
            count_character_animation_selector_matches(0, 0x1b) > 0) {
            result = 0.0f;
        } else {
            int32_t current_index = *(int32_t *)(void *)(character_state +
                                                          0xba4u);
            typedef struct { uint8_t kind[13]; int8_t value; uint8_t rest[6]; } Record;
            const uint8_t *metadata_base = *(const uint8_t **)(character_state + 0x1cf8u);
            const Record *records = (const Record *)(metadata_base + 0xd0);
            int8_t metadata_value = records[current_index].value;

            result = (float)((int32_t)metadata_value * 1000);
        }
    }

    *(float *)(void *)(character_state + 0x17d0u) = result;
    return 1;
}
