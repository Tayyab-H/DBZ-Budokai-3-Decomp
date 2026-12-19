#include "m2c_prelude.h"

M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_record_resources();
extern void (*D_00468460[])(u8 *);
extern u8 *D_00470570;

void initialize_character_render_slot_records(void)
{
  u8 *base;
  u8 *p;
  s32 i;
  base = D_00470570;
  p = base + 0x830;
  for (i = 0; i < (*((s32 *) (base + 0x88D8))); i++)
  {
    *((s8 *) (p + 0x2004)) = 1;
    *((s8 *) (p + 0x1FFB)) = 1;
    *((s16 *) (p + 0xCB6)) = 0;
    *((s8 *) (p + 0x2006)) = 0;
    D_00468460[0](p);
    record_character_animation_status_event(1, p);
    *((s8 *) (p + 0xCBD)) = 0;
    *((s16 *) (p + 0xCB4)) = 1;
    *((s32 *) (p + 0xCA4)) = 0x3F800000;
    *((s32 *) (p + 0xCA8)) = 0;
    *((s32 *) (p + 0x18D8)) = 1;
    reset_character_animation_record_resources(p, 1);
    p += 0x2020;
  }

}

