#include "m2c_prelude.h"

extern void poll_character_render_slot_callback();

s32 FUN_001cf730(void *arg0, void *arg1)
{
  s32 a2;
  void *temp_a1;
  temp_a1 = *((void **) (((s8 *) arg1) + 0x2C));
  a2 = *((s32 *) temp_a1);
  *((s8 *) (((s8 *) arg0) + 0x28)) = (s8) (*(((s32 *) temp_a1) + 1));
  *((s8 *) (((s8 *) arg0) + 0x29)) = (s8) a2;
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &poll_character_render_slot_callback;
  return 3;
}
