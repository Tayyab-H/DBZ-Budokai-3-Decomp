#include "lighting_scene_setup.h"

#include "character_light_callbacks.h"
#include "character_light_transform.h"
#include "collision_scene_records.h"
#include "render_data_context.h"
#include "render_scalar_state.h"
#include "tcb_scheduler.h"

#include <stdint.h>
#include <string.h>

/* Target 0x001E5970. Register the named lighting task and seed the first
 * setup callback's 0x30-byte context with the selected scene vector. */
void initialize_lighting_main_task(void);


/* Target 0x001E59F0. Allocate an owner and transform record for every
 * character-light entry, then initialize the complete owner span from the
 * current scene's light vector. */
void initialize_character_light_scene_owners(void);


/* Target 0x001E57C0. Dispatch through the indexed scene-setup callback. */
void dispatch_character_light_scene_callback(
    int32_t callback_index, int32_t selector, const void *setup_context);


/* Target 0x001E57F0. Seed the shared config from the current scene and ask
 * callback zero to initialize either the full entry span or entry zero. */
void dispatch_character_light_scene_with_current_vector(
    int32_t initialize_all);


/* Target 0x001E5870. Retire five fixed owner slots and clear both words of
 * each render-data entry after releasing the owner/transform pair. */
void release_character_light_scene_owners(void)
{
  volatile uint32_t *slots = (volatile uint32_t *) ((uint8_t *) g_render_data_base + 0x268);
  int32_t index;

  for (index = 0; index < 5; ++index)
  {
    release_character_light_transform_owner((CharacterLightTransformOwner *) ((uintptr_t) slots[0]));
    slots[0] = 0;
    slots[1] = 0;
    slots += 2;
  }
}





/* Target 0x001E58D0. Retire the previous matching task before registering
 * and seeding its replacement. */
void restart_lighting_main_task(void);


/* Target 0x001E5960. Retire matching [LIT] MAIN task records. */
void retire_lighting_main_task_records(void);


/* Target 0x001E5500. A selector of -1 visits the full light-entry span;
 * other selectors initialize exactly that indexed entry. */
void dispatch_character_light_scene_setup(int32_t selector,
                                          const void *setup_context);


extern uint32_t load_render_word(uint32_t base, uint32_t offset);


extern int32_t load_render_i32(uint32_t base, uint32_t offset);


extern int16_t load_render_i16(uint32_t base, uint32_t offset);


extern int8_t load_render_i8(uint32_t base, uint32_t offset);


extern float load_render_f32(uint32_t base, uint32_t offset);


/* Target 0x001E55C0. Run the per-frame character-light owner updates and
 * coordinate each owner with the shared render scalar. */
void update_character_light_main_task(void);

