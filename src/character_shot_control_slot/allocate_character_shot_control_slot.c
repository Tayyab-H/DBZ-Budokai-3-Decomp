#include "m2c_prelude.h"

u8 *allocate_character_shot_control_slot(u8 *arg0)
{
  s32 var_a2;
  s32 var_a1;
  u8 *temp_a1;
  u8 *var_v1;
  var_a2 = -1;
  var_a1 = 0;
  var_v1 = arg0;
  loop_1:
  if (((*((s16 *) (((s8 *) var_v1) + 0x198))) == 0) && ((*((s32 *) (((s8 *) var_v1) + 0x190))) == 0))
  {
    var_a2 = var_a1;
  }
  else
  {
    var_a1 += 1;
    var_v1 += 0x50;
    if (var_a1 < 0x10)
    {
      goto loop_1;
    }
  }

  if (var_a2 < 0)
  {
    return (void *) 0;
  }
  temp_a1 = arg0 + (var_a2 * 0x50);
  *((s16 *) (((s8 *) temp_a1) + 0x198)) = 1;
  *((s32 *) (((s8 *) temp_a1) + 0x194)) = 0;
  *((s16 *) (((s8 *) temp_a1) + 0x19A)) = 0;
  *((s8 *) (((s8 *) temp_a1) + 0x19E)) = (s8) (*((s32 *) (((s8 *) arg0) + 0x1350)));
  *((s8 *) (((s8 *) temp_a1) + 0x19F)) = (s8) (*((s32 *) (((s8 *) arg0) + 0x1350)));
  return temp_a1 + 0x150;
}

