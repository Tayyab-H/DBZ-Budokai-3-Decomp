#include "m2c_prelude.h"

s32 lookup_animation_hyper_mode_mask();
s32 roll_linked_character_animation_gate(void *);
extern u8 *D_00470570;

s32 query_linked_character_animation_gate(void *arg0)
{
  if (*(s8 *)((u8 *)arg0 + 0x1FF8) < 2)
    return 0;
  switch (*(s16 *)(D_00470570 + 0x7E2))
  {
    case 3:
      if (*(s8 *)(D_00470570 + 0x8977) != 3)
        return 0;
      break;
    case 4:
      if (lookup_animation_hyper_mode_mask() == 0x20000)
        return 1;
      break;
  }
  return roll_linked_character_animation_gate(arg0);
}
