#include "character_animation_state.h"
#include "render_data_context.h"
#include <stdint.h>
typedef struct {
 uint32_t object_address;
 uint32_t reserved_word;
 int16_t selector;
 uint16_t padding;
 float response_value;
} CharacterContactQueryOutput;
typedef struct {
 float blend;
 uint32_t mode;
 uint32_t reserved_08;
 uint32_t reserved_0c;
} CharacterContactBlendParameters;
extern uint8_t *D_00470570;
extern float query_collision_height(float, float, CharacterContactQueryOutput *);
extern int32_t read_character_light_mode_entry(void *);

static inline float clamp_response(float value, float low, float high) {
 return (!(value > high)) ? ((value < low) ? low : value) : high;
}
void update_character_contact_query_state(void *character_object, int32_t update_response_state)
{
  uint8_t *object = character_object;
  CharacterContactQueryOutput query_output;
  CharacterContactBlendParameters parameters;
  int32_t animation_mode;
  float next_response;
  query_output.reserved_word = 0;
  query_output.object_address = (uint32_t) ((uintptr_t) object);
  query_output.selector = -1;
  *((float *) (object + 0x1844)) = query_collision_height(*((float *) (object + 0x650)), *((float *) (object + 0x658)), (update_response_state) ? (&query_output) : (0));
  if (update_response_state)
  {
    animation_mode = read_character_light_mode_entry(*((void **) (object + 0xb7c)));
    next_response = ((float) (1.0f - query_output.response_value)) - (*((float *) (object + 0x1890)));
    *((float *) (object + 0x1890)) += (*((float *) (D_00470570 + 0x88f0))) * (0.05f * next_response);
    *((float *) (object + 0x1890)) = clamp_response(*((float *) (object + 0x1890)), 0.0f, 1.0f);
    if ((animation_mode != 3) && (animation_mode != 4))
    {
      parameters.blend = *((float *) (object + 0x1890));
      parameters.mode = 0x5000;
      parameters.reserved_08 = 0;
      parameters.reserved_0c = 0;
      insert_character_state_record_by_unsigned_key(object, &parameters);
    }
  }
}


