/* Behavior reconstruction of the scene effect template processing cluster. */
#include <stdint.h>
#include <string.h>

#include "scene_effect_template_init.h"

#define DBZ3_ADDR_EFFECT_TEMPLATE_WORDS 0x005c4100u
#define DBZ3_ADDR_EFFECT_TEMPLATE_BLOCKS 0x005c2100u
#define DBZ3_ADDR_EFFECT_TEMPLATE_VECTOR_A 0x00495700u
#define DBZ3_ADDR_EFFECT_TEMPLATE_VECTOR_B 0x00495740u
#define DBZ3_ADDR_EFFECT_TEMPLATE_ROWS 0x00495800u

extern void sample_effect_track_set_channels(float frame, void *track_set,
                                              int32_t track_index,
                                              float *output);

extern void copy_selected_effect_template_slot(uint32_t slot_index);


void store_effect_template_block_index(uint32_t block_index)
{
    g_effect_template_block_index = block_index;
}

void process_masked_effect_track_set(void *track_set, float *output_block,
                                    float frame);


void copy_masked_effect_rows_from_block(float *source_block);


void apply_effect_template_mask_to_current_block(void);


void initialize_effect_template_records_for_mask(uint32_t mask);

