#ifndef DBZ3_SCENE_EFFECT_TEMPLATE_INIT_H
#define DBZ3_SCENE_EFFECT_TEMPLATE_INIT_H

#include <stdint.h>
#include "scene_effect_template_state.h"

void initialize_effect_template_records_for_mask(uint32_t mask);
void store_effect_template_block_index(uint32_t block_index);
void process_masked_effect_track_set(void *track_set, float *output_block,
                                    float frame);
void copy_masked_effect_rows_from_block(float *source_block);
void apply_effect_template_mask_to_current_block(void);
void sample_effect_track_set_channels(float frame, void *track_set,
                                      int32_t track_index, float *output);

#endif
