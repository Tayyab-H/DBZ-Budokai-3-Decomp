#include "scene_render_support.h"

#include "render_state_helpers.h"
#include "character_component_render.h"
#include "render_packet_batch.h"
#include "vu_matrix_state.h"

#include <stddef.h>
#include <string.h>

extern void *allocate_16byte_aligned_block(uint32_t size);
extern void queue_zbuf_register_update(uint32_t selector, uint32_t value);
extern void fill_default_view_projection_parameters(float *parameters);
extern void *FUN_00132610(float first, float second, float *parameters);
extern void FUN_00136e80(uint32_t flags, uint64_t pass_through_a1,
                         uint64_t resource_index, uint64_t pass_through_a3,
                         uint64_t pass_through_t0);
extern void process_transform_matrix_context(void *context,
                                             const void *source_matrix,
                                             const uint32_t *descriptor,
                                             int initialize_context);
extern void transform_four_vectors_with_two_global_matrices(
    const void *input_matrix);
extern void prepare_dual_context_records(uint32_t selector);
extern int32_t process_resource_transform_object(
    const void *transform_object);
extern void queue_gs_scissor_rect(float *rectangle,
                                  uint32_t pixel_coordinates);
extern void *configure_view_projection_state(float horizontal_extent,
                                             float vertical_extent,
                                             float *parameters);
extern void build_viewport_transform_matrix(float destination[16],
                                            const void *viewport_context);
extern void set_global_float_quad(float x, float y, float z, float w);
extern int enqueue_dma_transfer(uint32_t queue_id, uint32_t channel,
                                uint32_t direction, uint32_t mode,
                                uint32_t tadr, uint32_t madr, uint32_t qwc,
                                uint32_t channel_register_0x80);

/* Target 0x001FB750. */
void set_scene_render_source_addresses(const void *first,
                                       const void *second);


/* Target 0x001FB760. The two Z-buffer updates bracket both render passes. */
void render_scene_resource_with_callback(
    void *render_state, void (*callback)(void));


/* Target 0x001FB500. Several packet/setup helpers still have provisional
 * names; their calls and arguments follow the target listing. */
void render_scene_resource_payload(void *render_state);


/* Target 0x001FB3B0. This prepares the viewport and VU state, queues the
 * renderer's six-qword DMA tag, runs the supplied callback, then restores
 * the saved GS/render state. The meaning of the low 28 tag bits is unknown. */
extern void *D_00470644;
extern void *D_0047CAC0[];
extern uint8_t D_003F0800[];
extern float D_00495A00[];
void run_scene_resource_dma_pass(void *render_state, void (*callback)(void))
{
  uint8_t * const state = (uint8_t *) render_state;
  int32_t saved_gs_state;
  uint32_t dma_tag;
  if ((render_state == ((void *) 0)) || (callback == ((void *) 0)))
  {
    return;
  }
  saved_gs_state = update_render_state_token_pair(0u, 0x0005c00du);
  update_render_state_words(0x1bc00f00u, 0u, 0u, 0x18c00a00u, 0u);
  (void) update_render_value_pair_b(0u, 5u);
  copy_global_render_float_quad((const uint32_t *) ((const void *) (((uint8_t *) render_state) + 0xe0u)));
  D_00470644 = state + 0x40u;
  D_0047CAC0[0] = (void *) scene_render_dma_tag_outside_view;
  (void) push_vu_register_state(D_003F0800);
  build_viewport_transform_matrix(D_00495A00, state + 0x40u);
  dma_tag = (*((const uint32_t *) ((const void *) (state + 0xf8u)))) & 0x0fffffffu;
  (void) enqueue_dma_transfer(0u, 1u, 1u, 0u, 0u, dma_tag, 6u, 0u);
  callback();
  (void) pop_vu_register_states(1u);
  (void) update_render_state_token_pair(0u, (uint32_t) saved_gs_state);
  update_render_state_words(0u, 0x1bc00f00u, 0u, 0u, 0u);
  set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
  D_0047CAC0[0] = 0;
}


/* Target 0x001FB260. The tag contains control flags at +0 and its center and
 * radius as four floats at +0x10. A return value of one rejects the tag. */
uint32_t scene_render_dma_tag_outside_view(const uint32_t *tag_words);


/* Target 0x001FB7E0. The allocation result is not null-checked before the
 * clear and VU-register stores. */
SceneRenderStateRecord *allocate_scene_render_state_record(
    const SceneRenderStateSource *source);
