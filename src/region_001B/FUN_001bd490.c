#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state(u8 *arg0, s32 arg1);

void FUN_001bd490(u8 *arg0)
{
  f32 var_f1;
  update_character_contact_query_state(arg0, 0);
  if ((*((s8 *) (((s8 *) arg0) + 0x1FF9))) == 0)
  {
    *((f32 *) (((s8 *) arg0) + 0x44)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1844)));
  }
  if ((*((s16 *) (((s8 *) arg0) + 0xCB4))) != 0)
  {
    *((f32 *) (((s8 *) arg0) + 0x17BC)) = 0.0f;
    return;
  }
  var_f1 = 0.1f * (*((f32 *) (((s8 *) arg0) + 0xCB8)));
  if (1.0f < var_f1)
  {
    var_f1 = 1.0f;
  }
  *((f32 *) (((s8 *) arg0) + 0x17BC)) = var_f1;
}

