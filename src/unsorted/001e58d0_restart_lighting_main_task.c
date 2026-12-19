#include "m2c_prelude.h"
#include "lighting_scene_setup.h"

#include "character_light_callbacks.h"
#include "character_light_transform.h"

#include "render_data_context.h"
#include "render_scalar_state.h"
#include "tcb_scheduler.h"

#include <stdint.h>
#include <string.h>

/* Target 0x001E58D0. Replace the named lighting task and seed the first
 * setup callback's 0x30-byte context with the selected scene vector. */
u8 *get_current_collision_scene_record_plus_10(void);
extern void retire_tcb_records_by_masks(u32, u32, s32);
void *memset_001258f8(void *, s32, u32);
typedef union { u128 aligned[3]; struct { s32 field; u8 padding[12]; u8 vector[16]; u8 tail[16]; } setup; } LightSetup;
extern void (*D_00469600[])(s32, const void *);
static inline void seed_light_setup(s32 option)
{
 LightSetup context;
 s32 selector;
 u8 *src;
 u8 *dst;
 selector=option != 0 ? 0 : -1;
 memset_001258f8(&context, 0, 0x30);
 context.setup.field=0;
 src=get_current_collision_scene_record_plus_10();
 dst=context.setup.vector;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
 D_00469600[0](selector, &context);
}

void restart_lighting_main_task(void)
{
  extern void update_character_light_main_task(void);
  retire_tcb_records_by_masks(0x20u, 0x10000000u, 1);
  (void) register_tcb((uintptr_t) (&update_character_light_main_task), 0, 0x5600u, 0x20u, 0x10000002u, g_lighting_main_task_name);
  seed_light_setup(1);
}
