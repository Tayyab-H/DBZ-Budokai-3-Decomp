#ifndef DBZ3_RENDER_STATE_STACK_H
#define DBZ3_RENDER_STATE_STACK_H

#include <stdint.h>

#ifndef DBZ3_ADDR_RENDER_STATE_STACK_CURRENT
#define DBZ3_ADDR_RENDER_STATE_STACK_CURRENT 0x004706CCu
#endif

#ifndef DBZ3_ADDR_RENDER_STATE_STACK_DEPTH
#define DBZ3_ADDR_RENDER_STATE_STACK_DEPTH 0x004706D4u
#endif

#ifndef DBZ3_ADDR_RENDER_STATE_MASK_STACK_TOP
#define DBZ3_ADDR_RENDER_STATE_MASK_STACK_TOP 0x004706D0u
#endif

#ifndef DBZ3_ADDR_RENDER_STATE_MASK_STACK_DEPTH
#define DBZ3_ADDR_RENDER_STATE_MASK_STACK_DEPTH 0x004706D8u
#endif

#ifndef DBZ3_ADDR_RENDER_RECORD_METADATA_WORD_A
#define DBZ3_ADDR_RENDER_RECORD_METADATA_WORD_A 0x00470704u
#endif

#ifndef DBZ3_ADDR_RENDER_RECORD_METADATA_HALFWORD
#define DBZ3_ADDR_RENDER_RECORD_METADATA_HALFWORD 0x00470708u
#endif

#ifndef DBZ3_ADDR_RENDER_RECORD_METADATA_WORD_B
#define DBZ3_ADDR_RENDER_RECORD_METADATA_WORD_B 0x0047070Cu
#endif

#ifndef DBZ3_ADDR_RENDER_STATE_DEFAULT_RECORD
#define DBZ3_ADDR_RENDER_STATE_DEFAULT_RECORD 0x0044FA60u
#endif

typedef struct RenderStateRecord {
    float values_00_0f[4];
    float values_10_1f[4];
    uint8_t channels_20_23[4];
    uint8_t bytes_24_2f[12];
    float values_30_3f[4];
    float values_40_4f[4];
} RenderStateRecord;

void update_render_state_record(const RenderStateRecord *delta);
void pop_render_state_record(void);
void push_render_state_record(const RenderStateRecord *source_or_null);
void load_default_render_state_record(RenderStateRecord *destination_or_null);
void push_render_state_mask(uint32_t set_bits, uint32_t clear_bits);
void pop_render_state_mask(void);
void apply_render_color_record(const void *sample_record);
void apply_render_position_vector(const float sample[4]);

#endif
