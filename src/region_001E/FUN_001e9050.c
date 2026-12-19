#include "m2c_prelude.h"

s32 FUN_002358a0(void *a);
s32 is_phase_in_window_centered_at_180(s32 a, float b);
s32 lookup_animation_hyper_mode_mask(void);
extern u8 *D_00470570;

s32 FUN_001e9050(u8 *arg0)
{
  s32 s0;
  u8 *s2;
  s32 m;
  s8 v;
  if (*(s8 *)(arg0 + 0x1FF8) < 2)
    return 0;
  s2 = D_00470570;
  s0 = 0;
  if (is_phase_in_window_centered_at_180(*(s32 *)(arg0 + 0x17AC), 200.0f) != 0)
    return 0;
  switch (*(s16 *)(s2 + 0x7E2))
  {
    case 3:
      if (*(s8 *)(D_00470570 + 0x8977) == 3)
        break;
      v = *(s8 *)(D_00470570 + 0x8979);
      switch (v)
      {
        case 0: s0 = 0; break;
        case 1: s0 = 1; break;
        case 2: s0 = 2; break;
      }
      return s0;
    case 4:
      m = lookup_animation_hyper_mode_mask();
      if (m & 0x10)
        return 1;
      if (m & 0x200)
        return 0;
      break;
  }
  return FUN_002358a0(arg0);
}
