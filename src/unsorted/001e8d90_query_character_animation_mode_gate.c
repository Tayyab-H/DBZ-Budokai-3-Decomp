#include "m2c_prelude.h"

u32 lookup_animation_hyper_mode_mask(void);
s32 roll_character_animation_mode_gate(void *,s32);
extern u8 *D_00470570;

s32 query_character_animation_mode_gate(void *arg0, s32 selector_mode)
{
  u32 mask;
  const u8 *runtime;
  if (*(s8 *)((u8 *)arg0 + 0x1FF8) < 2)
    return 0;
  runtime = D_00470570;
  switch (*(const s16 *)(runtime + 0x7E2))
  {
    case 3:
      if (*(const s8 *)(runtime + 0x8977) != 3)
        return 0;
      break;
    case 4:
      mask = lookup_animation_hyper_mode_mask();
      if (mask & 0x40000)
        return 1;
      if ((mask & 0x80000) &&
          (*(s16 *)(((u8 *)*((u8 **)(((u8 *)arg0) + 0x1354))) + 0xCAE)) == 0x27)
        return 1;
      return 0;
    default:
      break;
  }
  return roll_character_animation_mode_gate(arg0, selector_mode);
}
