#include "character_light_callbacks.h"
#include "quaternion_between_vectors.h"
#include "vu_matrix_rotation.h"
#include "vector_math.h"
#include "render_state_helpers.h"
#include "render_scalar_state.h"

#include <string.h>

#define DBZ3_ADDR_CHARACTER_LIGHT_MODE_TABLE 0x00447454u
#define DBZ3_ADDR_CHARACTER_LIGHT_INIT_TABLE 0x0046a760u
#define DBZ3_ADDR_CHARACTER_LIGHT_UPDATE_TABLE 0x0046a780u

/* Initializer table: 0x0046A760; per-frame updater table: 0x0046A780. */
typedef void (*CharacterLightInitializer)(
    CharacterLightTransformOwner *owner,
    const CharacterLightCallbackConfig *config);
typedef void (*CharacterLightUpdater)(CharacterLightTransformOwner *owner);

int16_t read_character_light_mode_entry(
    const CharacterLightSourceContext *source);


extern CharacterLightInitializer D_0046A760[];
void dispatch_character_light_initializer(CharacterLightTransformOwner *owner, const CharacterLightCallbackConfig *config)
{
  int32_t mode;
  if ((owner == 0) || (config == 0))
  {
    return;
    ;
  }
  mode = (int32_t) config->unknown_00[0];
  if ((mode >= 0) && (mode < 6))
  {
    owner->unknown_20_37[2] = 0;
    D_0046A760[(int32_t) config->unknown_00[0]](owner, config);
  }
}



void set_character_light_selector(CharacterLightTransformOwner *owner,
                                  int32_t selector);


void dispatch_character_light_update(CharacterLightTransformOwner *owner);


void character_light_init_mode_0(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);


void character_light_init_mode_1(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);


void character_light_init_mode_2(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);


void character_light_init_mode_3(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);


void character_light_init_mode_4(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);


extern void FUN_00139de0(TransformRecord50 *record, uint32_t source,
                         uint32_t parameter, float initial_value);
static float character_light_word_as_float(uint32_t word);

void character_light_init_mode_5(CharacterLightTransformOwner *owner,
                                 const CharacterLightCallbackConfig *config);


extern void FUN_00139de0(TransformRecord50 *record, uint32_t source,
                         uint32_t parameter, float initial_value);

extern float character_light_word_as_float(uint32_t word);


extern uint32_t character_light_float_as_word(float value);


extern void push_vu_register_state(const void *replacement_context);
extern void pop_vu_register_states(uint32_t count);
extern float FUN_0011f4c0(float radians);
extern void apply_quaternion_sandwich_with_optional_offset(
    float result[4], const float value[4], const float rotation[4],
    const float *offset);

/* The target uses CVT.W.S here, so preserve the active FCSR rounding mode. */
asm int32_t character_light_cvt_w_s(float value);


/* These VU operations apply vf28/vf29/vf30 as a four-column transform. */
asm void character_light_transform_by_vu_matrix(
    const float source[4], float destination[4]);


void character_light_update_mode_0(CharacterLightTransformOwner *owner);


void character_light_update_mode_1(CharacterLightTransformOwner *owner);


static const float (*character_light_get_owner_vector_pair(
    const CharacterLightTransformOwner *owner))[4]
{
    if (owner->source_vector_pair_handle == 0) {
        return 0;
    }
    return *owner->source_vector_pair_handle;
}

void character_light_update_mode_2(CharacterLightTransformOwner *owner);


void character_light_update_mode_3(CharacterLightTransformOwner *owner);


void character_light_update_mode_4(CharacterLightTransformOwner *owner);


void character_light_update_mode_5(CharacterLightTransformOwner *owner,
                                   const CharacterLightCallbackConfig *config);

