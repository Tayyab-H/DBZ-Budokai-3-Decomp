#include "character_component_state.h"
#include "character_component_update.h"
#include "render_state_helpers.h"
#include "vu_matrix_state.h"
#include <stdint.h>

extern void set_resource_translation_context(const void *, uint32_t);
int32_t install_character_transform_resource_context(const void *);
extern void set_global_float_quad(float, float, float, float);

void prepare_character_component_render_state(const void *character_record, const void *optional_context)
{
    const uint8_t *character = (const uint8_t *)character_record;
    uint64_t saved_render_control;
    if (character_record != 0 && *((const void * const *)(character + 0x4c)) != 0)
    {
        if (optional_context != 0)
            (void)install_character_transform_resource_context(*((const void * const *)(character + 0x4c)));
        if (character_record != 0)
        {
            advance_character_component_set((void *)*((const void * const *)(character + 0x58)));
            prepare_resource_transform_matrix(*((const void * const *)(character + 0x4c)));
        }
        if (character_record != 0)
        {
            copy_global_render_float_quad(get_render_float_quad_source());
            update_render_state_words(0x13c00720u, 0u, 0u, 0x10400200u, 0u);
            set_resource_translation_context(*((const void * const *)(character + 0x5c)), *((const uint32_t *)(character + 0x60)));
            (void)process_resource_transform_object(*((const void * const *)(character + 0x4c)));
            set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
            update_render_state_words(0u, 0x13c00720u, 0u, 0u, 0u);
        }
        if (character_record != 0)
        {
            saved_render_control = get_shared_render_control_value();
            update_render_state_words(0x20000000u, 0u, 0u, 0x20000000u, 0u);
            (void)update_render_value_pair_a(1u, saved_render_control);
            set_resource_translation_context(*((const void * const *)(character + 0x5c)), *((const uint32_t *)(character + 0x60)));
            (void)process_resource_transform_object(*((const void * const *)(character + 0x4c)));
            update_render_state_words(0u, 0x20000000u, 0u, 0u, 0u);
            (void)update_render_value_pair_a(1u, 0x44u);
        }
        if (character_record != 0)
        {
            if ((get_render_feature_flags() & 2u) != 0u && get_shared_render_control_value() != 0x44u)
            {
                saved_render_control = get_shared_render_control_value();
                set_shared_render_control_value(0x44u);
                copy_global_render_float_quad((const uint32_t *)get_render_parameter_block());
                update_render_state_words(0x10000f20u, 0u, 0u, 0x10000a00u, 0u);
                set_resource_translation_context(*((const void * const *)(character + 0x5c)), *((const uint32_t *)(character + 0x60)));
                (void)process_resource_transform_object(*((const void * const *)(character + 0x4c)));
                set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
                update_render_state_words(0u, 0x10000f20u, 0u, 0u, 0u);
                set_shared_render_control_value(saved_render_control);
            }
        }
    }
}
