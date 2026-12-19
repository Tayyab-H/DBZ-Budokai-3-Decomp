#include <stdint.h>

#include "gs_display_mode.h"
#include "render_state_helpers.h"
#include "vu_matrix_state.h"

extern void FUN_00133780(uint32_t selector, uint32_t value);
extern void set_global_float_quad(float x, float y, float z, float w);
extern void prepare_dual_context_records(uint32_t selector);
extern void set_render_control_flag_0x80(uint32_t enabled);
extern void initialize_identity_matrix(void *destination);
extern void set_render_context_mode(int32_t mode);
extern void fill_default_view_projection_parameters(float *parameters);
extern void *configure_view_projection_state(float horizontal_extent,
                                             float vertical_extent,
                                             float *parameters);
extern void transform_four_vectors_with_two_global_matrices(
    const void *input_matrix);
extern void queue_gs_scissor_rect(float *rectangle,
                                  uint32_t pixel_coordinates);

extern volatile uint32_t g_mode_render_state_word_b_00470250;
extern volatile uint32_t g_mode_render_state_word_a_0046fd20;
extern volatile uint32_t g_mode_render_context_reset_word_00470238;
extern const uint32_t g_mode_vu_render_state_context_003f0800;

/* 0x001EF100: establish the shared mode/render baseline used by the renderer. */
void initialize_mode_render_state(void)
{
    float projection_parameters[24];

    (void)update_render_state_token_pair(2u, 0x0005040au);
    FUN_00133780(2u, 0u);
    (void)update_render_value_pair_a(2u, 0x44u);
    (void)update_render_value_pair_b(2u, 5u);

    g_mode_render_state_word_b_00470250 = 0u;
    g_mode_render_state_word_a_0046fd20 = UINT32_MAX;
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    prepare_dual_context_records(2u);
    g_mode_render_context_reset_word_00470238 = 0u;
    set_render_control_flag_0x80(0u);
    initialize_vu_matrix_state_stack();
    initialize_identity_matrix((void *)0);
    set_render_context_mode(1);

    fill_default_view_projection_parameters(projection_parameters);
    (void)configure_view_projection_state(
        0.0f, 0.0f, projection_parameters);
    transform_four_vectors_with_two_global_matrices(
        (const void *)&g_mode_vu_render_state_context_003f0800);
    queue_gs_scissor_rect((float *)0, 0u);
    set_gs_display_output_option(1u);
}
