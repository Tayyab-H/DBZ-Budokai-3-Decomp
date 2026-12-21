#include "m2c_prelude.h"

typedef struct { float v[4]; } V4 __attribute__((aligned(16)));
void advance_character_frame_state_with_unit_scale(void *, s32);
void record_character_animation_status_event(s32, void *);
void update_character_contact_query_state(void *, s32);
extern void (*D_004684E8[])(void *);

void FUN_001b5db0(u8 *arg0)
{
  advance_character_frame_state_with_unit_scale(arg0, 0);
  update_character_contact_query_state(arg0, 0);
  {
    u8 *vu_dst = arg0 + 0x40;
    u8 *vu_src = arg0 + 0x100;
    /* VU0 macro code */
    asm volatile {
lqc2 vf1, 0(vu_src)
sqc2 vf1, 0(vu_dst)
}
  }
  if (*(s32 *)(arg0 + 0xC64) != 0)
  {
    float d = *(f32 *)(arg0 + 0x44) + *(f32 *)(*(u8 **)(arg0 + 0xBB4) + 0xC) - *(f32 *)(arg0 + 0x1844);
    arg0[0x1FF9] = 1;
    if (d <= 25.0f)
      arg0[0x1FF9] = 0;
    arg0[0x2004] = 1;
    arg0[0x1FFB] = 1;
    *(s16 *)(arg0 + 0xCB6) = 0;
    arg0[0x2006] = 0;
    D_004684E8[0](arg0);
    record_character_animation_status_event(1, arg0);
  }
}
