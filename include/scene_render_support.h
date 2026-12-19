#ifndef DBZ3_SCENE_RENDER_SUPPORT_H
#define DBZ3_SCENE_RENDER_SUPPORT_H

#include <stdint.h>

typedef struct SceneRenderStateRecord {
    uint8_t saved_vu_registers[0x40];
    uint8_t opaque_40[0xa0];
    float default_vector_e0[4];
    uint32_t source_word_4c_f0;
    uint32_t source_word_58_f4;
    uint8_t opaque_f8[8];
} SceneRenderStateRecord;

typedef struct SceneRenderStateSource {
    uint8_t opaque_00[0x4c];
    uint32_t word_4c;
    uint8_t opaque_50[8];
    uint32_t word_58;
} SceneRenderStateSource;

/* Target 0x001FB750; saves two shared source addresses used by scene drawing. */
void set_scene_render_source_addresses(const void *first, const void *second);

/* Target 0x001FB760; runs the scene renderer and then its callback. */
void render_scene_resource_with_callback(
    void *render_state, void (*callback)(void));

/* Target 0x001FB500; prepares camera and GS state, then draws the resource. */
void render_scene_resource_payload(void *render_state);

/* Target 0x001FB3B0; configures render/VU state, queues the scene DMA tag,
 * invokes the supplied work callback, and restores the saved render state. */
void run_scene_resource_dma_pass(void *render_state,
                                 void (*callback)(void));

/* Target 0x001FB260; returns one for tags rejected by its view-volume test. */
uint32_t scene_render_dma_tag_outside_view(const uint32_t *tag_words);

/* Target 0x001FB7E0; allocates a render record with the current VU registers. */
SceneRenderStateRecord *allocate_scene_render_state_record(
    const SceneRenderStateSource *source);

#endif
