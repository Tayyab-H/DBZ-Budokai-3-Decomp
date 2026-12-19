#ifndef DBZ3_RENDER_STATE_HELPERS_H
#define DBZ3_RENDER_STATE_HELPERS_H

#include <stdint.h>

#ifndef DBZ3_ADDR_RENDER_STATE_WORD_A
#define DBZ3_ADDR_RENDER_STATE_WORD_A 0x0046fd20u
#endif

#ifndef DBZ3_ADDR_RENDER_STATE_WORD_B
#define DBZ3_ADDR_RENDER_STATE_WORD_B 0x00470250u
#endif

#ifndef DBZ3_ADDR_RENDER_CONTEXT_RESET_WORD
#define DBZ3_ADDR_RENDER_CONTEXT_RESET_WORD 0x00470238u
#endif

#ifndef DBZ3_ADDR_RENDER_VALUE_PAIR_A
#define DBZ3_ADDR_RENDER_VALUE_PAIR_A 0x003f01c0u
#endif

#ifndef DBZ3_ADDR_RENDER_VALUE_PAIR_B
#define DBZ3_ADDR_RENDER_VALUE_PAIR_B 0x003f01d0u
#endif

#ifndef DBZ3_ADDR_RENDER_STATE_TOKEN_PAIR
#define DBZ3_ADDR_RENDER_STATE_TOKEN_PAIR 0x0046fd18u
#endif

#ifndef DBZ3_ADDR_SHARED_RENDER_CONTROL
#define DBZ3_ADDR_SHARED_RENDER_CONTROL 0x00470090u
#endif

#ifndef DBZ3_ADDR_RENDER_FEATURE_FLAGS
#define DBZ3_ADDR_RENDER_FEATURE_FLAGS 0x004708c0u
#endif

#ifndef DBZ3_ADDR_RENDER_PARAMETER_BLOCK
#define DBZ3_ADDR_RENDER_PARAMETER_BLOCK 0x004542c0u
#endif

#ifndef DBZ3_ADDR_RENDER_FLOAT_QUAD
#define DBZ3_ADDR_RENDER_FLOAT_QUAD 0x003f01e0u
#endif

#ifndef DBZ3_ADDR_RENDER_FLOAT_QUAD_SOURCE
#define DBZ3_ADDR_RENDER_FLOAT_QUAD_SOURCE 0x004542b0u
#endif

#ifndef DBZ3_ADDR_RENDER_SOURCE_VECTOR
#define DBZ3_ADDR_RENDER_SOURCE_VECTOR 0x00454290u
#endif

#ifndef DBZ3_ADDR_DERIVED_RENDER_DIRECTION
#define DBZ3_ADDR_DERIVED_RENDER_DIRECTION 0x00454280u
#endif

#ifndef DBZ3_ADDR_RENDER_AUX_VECTOR
#define DBZ3_ADDR_RENDER_AUX_VECTOR 0x004542a0u
#endif

#ifndef DBZ3_ADDR_RENDER_AUX_SCALAR
#define DBZ3_ADDR_RENDER_AUX_SCALAR 0x004708c8u
#endif

#ifndef DBZ3_ADDR_ACTIVE_RENDER_DIRECTION_PAIR
#define DBZ3_ADDR_ACTIVE_RENDER_DIRECTION_PAIR 0x004708c4u
#endif

#ifndef DBZ3_ADDR_RENDER_ALPHA_WORD
#define DBZ3_ADDR_RENDER_ALPHA_WORD 0x00470260u
#endif

#ifndef DBZ3_ADDR_RENDER_PACKED_COLOR_WORD
#define DBZ3_ADDR_RENDER_PACKED_COLOR_WORD 0x00470264u
#endif

void update_render_state_words(uint32_t clear_mask, uint32_t set_a,
                               uint32_t toggle_a, uint32_t set_b,
                               uint32_t toggle_b);

uint64_t update_render_value_pair_a(uint32_t selector, uint64_t value);
uint64_t update_render_value_pair_b(uint32_t selector, uint64_t value);
int32_t update_render_state_token_pair(uint32_t selector, uint32_t value);

void *get_render_parameter_block(void);
void set_shared_render_control_value(uint64_t value);
uint64_t get_shared_render_control_value(void);
uint32_t get_render_feature_flags(void);
void set_render_feature_bit_0(uint32_t enabled);
int32_t is_render_feature_bit_0_set(void);
void mask_and_set_render_feature_flags(uint32_t keep_mask,
                                      uint32_t set_mask);
const uint32_t *get_render_float_quad_source(void);
void set_render_float_quad_source(const uint32_t source[4]);
const float *get_render_source_vector(void);
void set_render_source_vector(const float source_vector[4]);
const float *get_derived_render_direction(void);
const float (*get_active_render_direction_pair(void))[4];
void update_derived_render_direction(const float source_vector[4]);
void set_shared_render_aux_vector(const float source_vector[4]);
const float *get_shared_render_aux_vector(void);
void set_shared_render_aux_scalar(float value);
float get_shared_render_aux_scalar(void);
void copy_global_render_float_quad(const uint32_t source[4]);
uint32_t exchange_render_packed_color_word(uint32_t packed_color);
void set_render_alpha_factor(float alpha);
int32_t render_cvt_w_s(float value);

#endif
