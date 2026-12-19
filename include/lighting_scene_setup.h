#ifndef DBZ3_LIGHTING_SCENE_SETUP_H
#define DBZ3_LIGHTING_SCENE_SETUP_H

#include <stdint.h>

typedef void (*LightingSceneSetupCallback)(int32_t selector,
                                           const void *setup_context);

/* ELF callback table at 0x00469600; entry 0 points to 0x001E5500. */
extern LightingSceneSetupCallback g_lighting_scene_setup_callbacks[];
/* ELF task label at 0x00469608: "[LIT] MAIN". */
extern const char g_lighting_main_task_name[];

void initialize_lighting_main_task(void);
void initialize_character_light_scene_owners(void);
void dispatch_character_light_scene_callback(
    int32_t callback_index, int32_t selector, const void *setup_context);
void dispatch_character_light_scene_with_current_vector(
    int32_t initialize_all);
void release_character_light_scene_owners(void);
void restart_lighting_main_task(void);
void retire_lighting_main_task_records(void);
void dispatch_character_light_scene_setup(int32_t selector,
                                          const void *setup_context);
void update_character_light_main_task(void);

#endif
