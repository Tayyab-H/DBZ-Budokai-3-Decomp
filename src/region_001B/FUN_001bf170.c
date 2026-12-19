#include "m2c_prelude.h"

M2C_UNK FUN_001abd30();
M2C_UNK update_character_contact_query_state();

void FUN_001bf170(u8 *arg0)
{
  s8 *new_var;
  new_var = (s8 *) arg0;
  if (!((*((f32 *) (new_var + 0xCB8))) < 4.0f))
  {
    *((u16 *) (new_var + 0xCB2)) = 2U;
    if ((*((s8 *) (new_var + 0x2010))) != 0)
    {
      *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x8000);
    }
    if ((*((s8 *) (new_var + 0x2011))) != 0)
    {
      *((u16 *) (new_var + 0xCB2)) = (u16) ((*((u16 *) (new_var + 0xCB2))) | 0x4000);
    }
    *((s8 *) (new_var + 0x1FFD)) = 1;
  }
  update_character_contact_query_state(arg0, 0);
  if ((*((s8 *) (new_var + 0x1FF9))) == 0)
  {
    *((f32 *) (new_var + 0x44)) = (f32) (*((f32 *) (new_var + 0x1844)));
  }
  *((s32 *) (new_var + 0x17BC)) = 0x3E99999A;
  if ((*((u16 *) (new_var + 0xCB2))) & 2)
  {
    FUN_001abd30(arg0 + 0x1360);
  }
}

