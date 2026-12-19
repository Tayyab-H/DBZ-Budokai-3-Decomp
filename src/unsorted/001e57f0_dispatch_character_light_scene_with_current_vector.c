#include "m2c_prelude.h"
void *get_current_collision_scene_record_plus_10(void);
void *memset_001258f8(void *, s32, u32);
typedef union { u128 aligned[3]; struct { s32 field; u8 padding[12]; u8 vector[16]; u8 tail[16]; } setup; } LightSetup;
extern void (*D_00469600[])(s32, const void *);
void dispatch_character_light_scene_with_current_vector(s32 option)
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
