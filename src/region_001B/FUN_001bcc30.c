#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state();

void FUN_001bcc30(void *arg0)
{
  s8 *new_var;
  u16 *new_var3;
  s8 *new_var2;
  *((s32 *) (((s8 *) arg0) + 0x17BC)) = 0x3DCCCCCD;
  new_var3 = (s8 *) arg0;
  new_var2 = new_var3;
  if (!((*((f32 *) (((s8 *) arg0) + 0xCB8))) < 4.0f))
  {
    ;
    *((u16 *) (new_var2 + 0xCB2)) = 1U;
    if ((*((s8 *) (((s8 *) arg0) + 0x2010))) != 0)
    {
      *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x8000);
    }
    if ((*((s8 *) (((s8 *) arg0) + 0x2011))) != 0)
    {
      *(new_var3 = (u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | 0x4000);
    }
  }
  update_character_contact_query_state(arg0, 0);
  if ((*((s8 *) (((s8 *) arg0) + 0x1FF9))) == 0)
  {
    *((f32 *) (((s8 *) arg0) + 0x44)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1844)));
  }
}




