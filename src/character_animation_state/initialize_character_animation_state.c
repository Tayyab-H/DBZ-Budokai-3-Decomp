#include <stdint.h>

typedef uint8_t u8;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

void *memset_001258f8(void *destination, int value, unsigned int bytes);
void select_character_animation_variant(u8 *arg0, s32 arg1);
s32 refresh_character_animation_resource_binding(u8 *arg0);
typedef struct CharacterResourceCacheRecord CharacterResourceCacheRecord;
void update_motion_track_sample_history(CharacterResourceCacheRecord *record,
                                       int8_t requested_selector,
                                       uint8_t sample_value);
extern u8 *D_00470570;

#define FIELD(type, object, offset) (*(type *)(void *)((u8 *)(object) + (offset)))

/* Reset one 0x680-byte embedded animation bank. The owner supplies its
 * existing resource-cache record; the sample helper handles the reset. */
void initialize_character_animation_state(u8 *arg0)
{
  s32 render_sample;
  u8 *slot_four;
  s8 *state_bytes;
  FIELD(s32, arg0, 0x5F0) = 0x100;
  FIELD(s64, arg0, 0x5F8) = 0x42;
  FIELD(s32, arg0, 0x600) = 0;
  select_character_animation_variant(arg0, -1);
  refresh_character_animation_resource_binding(arg0);
  FIELD(s8, arg0, 0x66C) = 1;
  FIELD(s8, arg0, 0x66D) = 0;
  FIELD(s8, arg0, 0x66E) = 0;
  render_sample = *((s32 *) (((s8 *) D_00470570) + 0x824));
  memset_001258f8(arg0 + 0x2D0, 0, 0x250);
  FIELD(s16, arg0, 0x494) = 0;
  FIELD(s32, arg0, 0x48C) = 0xBF800000;
  FIELD(s32, arg0, 0x484) = 0x3F800000;
  FIELD(s32, arg0, 0x488) = 0;
  FIELD(s8, arg0, 0x47E) = 0;
  slot_four = arg0 + 0x390;
  FIELD(s8, arg0, 0x47F) = 0;
  FIELD(s8, arg0, 0x480) = 0;
  FIELD(s8, arg0, 0x478) = 0;
  FIELD(s32, arg0, 0x470) = 0;
  *((u8 **) (((s8 *) arg0) + 0x450)) = (u8 *) (arg0 + 0x2D0);
  *((u8 **) (((s8 *) arg0) + 0x454)) = (u8 *) (arg0 + 0x300);
  state_bytes = (s8 *) arg0;
  *((u8 **) (state_bytes + 0x458)) = (u8 *) (arg0 + 0x330);
  *((u8 **) (state_bytes + 0x45C)) = (u8 *) (arg0 + 0x360);
  *((u8 **) (state_bytes + 0x460)) = slot_four;
  *((u8 **) (state_bytes + 0x464)) = (u8 *) (arg0 + 0x3C0);
  *((u8 **) (state_bytes + 0x468)) = (u8 *) (arg0 + 0x3F0);
  *((u8 **) (state_bytes + 0x46C)) = (u8 *) (arg0 + 0x420);
  FIELD(s8, state_bytes, 0x479) = 0;
  FIELD(s8, state_bytes, 0x47A) = 0;
  FIELD(s8, state_bytes, 0x47B) = 0;
  FIELD(s8, state_bytes, 0x47C) = 0;
  FIELD(s8, state_bytes, 0x47D) = 0;
  FIELD(s32, state_bytes, 0x514) = 0;
  FIELD(s32, state_bytes, 0x474) = render_sample;
  FIELD(s32, state_bytes, 0x490) = 0;
  update_motion_track_sample_history(FIELD(CharacterResourceCacheRecord *, state_bytes, 0x540), 0, 0);
  FIELD(s32, state_bytes, 0x640) = -1;
  FIELD(s32, state_bytes, 0x644) = 0;
  FIELD(s32, state_bytes, 0x648) = 0;
  FIELD(s32, state_bytes, 0x654) = 0x3F800000;
  FIELD(s32, state_bytes, 0x658) = 0;
  FIELD(s32, state_bytes, 0x64C) = 0x3F800000;
  FIELD(s32, state_bytes, 0x5F0) = 0;
}
