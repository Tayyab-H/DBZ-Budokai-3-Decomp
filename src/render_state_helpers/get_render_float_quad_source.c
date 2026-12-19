#include "render_state_helpers.h"

#include <stdint.h>
#include <string.h>

#include "vector_math.h"

void update_render_state_words(uint32_t clear_mask, uint32_t set_a,
                               uint32_t toggle_a, uint32_t set_b,
                               uint32_t toggle_b);


extern uint64_t update_render_value_pair(uintptr_t pair_address,
                                         uint32_t selector, uint64_t value);


uint64_t update_render_value_pair_a(uint32_t selector, uint64_t value);


uint64_t update_render_value_pair_b(uint32_t selector, uint64_t value);


/* Target 0x001339D0 updates one or both saved render-state words and returns
 * the old slot selected by selector==1 (slot 1), otherwise slot 0. */
int32_t update_render_state_token_pair(uint32_t selector, uint32_t value);


/* Target 0x0029D4A0 returns the address of the shared render parameter block.
 * The block's fields are not yet identified. */
void *get_render_parameter_block(void);


/* Targets 0x0029D4B0 and 0x0029D4C0 store/load the same 64-bit value. */
void set_shared_render_control_value(uint64_t value);


uint64_t get_shared_render_control_value(void);


/* Target 0x0029D8D0 returns the raw global word used by the cloth draw gate. */
uint32_t get_render_feature_flags(void);


/* Targets 0x0029D860 and 0x0029D8A0 set/query bit 0 of the shared word. */
void set_render_feature_bit_0(uint32_t enabled);


int32_t is_render_feature_bit_0_set(void);


/* Target 0x0029D8B0 performs two volatile writes: mask, then OR. */
void mask_and_set_render_feature_flags(uint32_t keep_mask,
                                      uint32_t set_mask);


/* Target 0x0029D540 returns this adjacent float-quad source address. Its
 * higher-level role is still unknown. */
extern uint32_t D_004542B0[4];

const uint32_t *get_render_float_quad_source(void)
{
    return D_004542B0;
}

/* Target 0x0029D4D0 copies a source vec4 or installs the vf0 default. */
void set_render_float_quad_source(const uint32_t source[4]);


/* Targets 0x0029D730 and 0x0029D7E0 expose adjacent 16-byte render vectors.
 * The first is used as the source direction for transform-context setup;
 * the second is the shared direction written by 0x0029D740. */
const float *get_render_source_vector(void);


/* Target 0x0029D6C0 installs the canonical downward vector on a null input;
 * otherwise it copies the supplied vector and normalizes XYZ in place. */
void set_render_source_vector(const float source_vector[4]);


const float *get_derived_render_direction(void);


/* Target 0x0029D7F0 returns the pointer stored in this global slot. */
const float (*get_active_render_direction_pair(void))[4]
{
    return *(const float (**)[4])(uintptr_t)
        DBZ3_ADDR_ACTIVE_RENDER_DIRECTION_PAIR;
}

/* Target 0x0029D740 updates the shared direction at 0x00454280. A supplied
 * vector takes precedence; otherwise the helper derives a direction from
 * the optional pair at 0x004708C4, or installs the downward default. */
void update_derived_render_direction(const float source_vector[4]);


/* Targets 0x0029D660 and 0x0029D690 write/read this VU vec4 state. */
void set_shared_render_aux_vector(const float source_vector[4]);


const float *get_shared_render_aux_vector(void);


/* Targets 0x0029D6A0 and 0x0029D6B0 write/read one shared float. */
void set_shared_render_aux_scalar(float value);


float get_shared_render_aux_scalar(void);


/* Target 0x001339B0 copies four raw words to the shared float-quad state. */
void copy_global_render_float_quad(const uint32_t source[4]);


/* Target 0x00133D80 exchanges the packed-color word and returns its old value. */
uint32_t exchange_render_packed_color_word(uint32_t packed_color);


/* Preserve the target's active-FCSR CVT.W.S behavior for these float fields. */
asm int32_t render_cvt_w_s(float value);


/* Target 0x00133D90 stores (255 - alpha*255), scaled by sixteen. */
void set_render_alpha_factor(float alpha);

