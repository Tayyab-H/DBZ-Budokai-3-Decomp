#include "m2c_prelude.h"

M2C_UNK FUN_002152e0();
extern u8 *D_00470130;

s32 reconcile_atr_effect_context_mask(u8 *arg0, s32 var_a1)
{
  s16 temp_v1;
  u8 *new_var;
  new_var = arg0 + 0x20;
  if ((*((s16 *) (((s8 *) arg0) + 0x58))) & 0x80)
  {
    var_a1 = 0;
  }
  else
  {
    var_a1 = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) new_var) + 0x14)))) + 0x1350));
  }
  temp_v1 = *((s16 *) (((s8 *) D_00470130) + 0x4D86));
  if (temp_v1 & 0x8000)
  {
    FUN_002152e0();
    return 1;
  }
  if (var_a1 == 0 && (temp_v1 & 0x2000))
  {
    FUN_002152e0();
    if ((*((s16 *) (((s8 *) D_00470130) + 0x4D84))) == 0)
    {
      *((s16 *) (((s8 *) D_00470130) + 0x4D86)) &= ~0x2000;
    }
    return 1;
  }
  if ((var_a1 == 1) && (temp_v1 & 0x1000))
  {
    FUN_002152e0();
    if ((*((s16 *) (((s8 *) D_00470130) + 0x4D84))) == 0)
    {
      *((s16 *) (((s8 *) D_00470130) + 0x4D86)) &= ~0x1000;
    }
    return 1;
  }
  return 0;
}
