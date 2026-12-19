#include "character_cloth_render.h"
#include "character_cloth_component.h"
#include "render_state_helpers.h"
#include "vu_matrix_state.h"

#include <stdint.h>

/* These helpers manage the target's graphics/primitive state. Their exact
 * engine-level names remain unknown, so their original addresses are kept. */
extern void FUN_00137fc0(int32_t enabled);
extern void FUN_00134690(int32_t a0, uint32_t a1, int32_t a2,
                         uint32_t a3, uint64_t a4, int32_t a5);
extern void FUN_00137d20(int32_t continuation);
extern void FUN_00136310(const void *upper_vertex, const void *lower_vertex);
extern void FUN_00135c60(const void *vertex, const void *normal,
                         const void *texture_coordinate);
extern void FUN_00137ee0(void);
extern void set_resource_translation_context(const void *resource_header,
                                             uint32_t relocated_base);
extern void FUN_001339b0(const void *render_parameter_block);
extern void set_global_float_quad(float x, float y, float z, float w);

/* Target 0x001D25B0. Draws the base cloth surface and conditionally performs
 * a second state-controlled draw. The state words are retained as values;
 * their GS protocol-level names remain unresolved. */
void draw_character_cloth_component(CharacterClothComponent *component)
{
    uint64_t previous_control;
    uint32_t feature_flags;

    if (component == 0) {
        return;
    }

    if (component != 0) {
        previous_control = get_shared_render_control_value();
        (void)update_render_value_pair_a(1u, previous_control);
        set_resource_translation_context(
            component->render_resource_context->resource_header,
            component->render_resource_context->relocated_base);
        draw_character_cloth_grid_configured_surface(
            (const CharacterClothRenderData *)component->cloth_grid);
        (void)update_render_value_pair_a(1u, 0x44u);
    }

    if (component == 0) {
        return;
    }

    feature_flags = get_render_feature_flags();
    if ((feature_flags & 2u) != 0u &&
        get_shared_render_control_value() != 0x44u) {
        previous_control = get_shared_render_control_value();
        set_shared_render_control_value(0x44u);
        FUN_001339b0(get_render_parameter_block());
        update_render_state_words(0x10000f20u, 0u, 0u,
                                  0x10000a00u, 0u);

        if (component != 0) {
            (void)update_render_value_pair_a(
                1u, get_shared_render_control_value());
            set_resource_translation_context(
                component->render_resource_context->resource_header,
                component->render_resource_context->relocated_base);
            draw_character_cloth_grid_configured_surface(
                (const CharacterClothRenderData *)component->cloth_grid);
            (void)update_render_value_pair_a(1u, 0x44u);
        }

        set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
        update_render_state_words(0u, 0x10000f20u, 0u,
                                  0u, 0u);
        set_shared_render_control_value(previous_control);
    }
}

/* Target 0x001D16F0. This is a separate configured surface path from the
 * simpler 0x001D15C0 renderer. The two render words stay opaque because their
 * full GS protocol meaning is not established. */
void draw_character_cloth_grid_configured_surface(
    const CharacterClothRenderData *cloth);

/* Target 0x001D15C0. The vertex records are transformed and emitted in
 * adjacent row pairs; width/height are signed halfwords from the descriptor. */
void draw_character_cloth_grid(const CharacterClothRenderData *cloth);


/* Target 0x001D2580. This small caller adapter receives a pointer slot and
 * forwards its pointee to the cloth-grid renderer when the slot exists. */
void draw_character_cloth_grid_from_slot(
    const CharacterClothRenderData *const *cloth_slot);

