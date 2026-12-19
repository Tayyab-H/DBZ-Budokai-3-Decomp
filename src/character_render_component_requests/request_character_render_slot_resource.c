#include "m2c_prelude.h"

u8 * create_character_resource_context();
s32 queue_file_read_by_id();

s32 request_character_render_slot_resource(u8 *arg0, s32 arg1)
{
  s32 temp_a0;
  s32 new_var2[2];
  s32 var_s2;
  u32 *temp_v0;
  u8 *temp_v0_2;
  u8 *temp_v0_3;
  s8 *new_var;
  u8 *temp_v1;
  new_var2[0] = arg1 * 4;
  temp_v0 = (u32 *) (new_var2[0] + (u32) arg0);
  if ((*((u8 **) (((s8 *) temp_v0) + 0x1DB8))) != ((void *) 0))
  {
    var_s2 = 0;
  }
  else
  {
    temp_v0_2 = (unsigned char *) ((*((s32 *) (((s8 *) arg0) + 0x1CF8))) + (arg1 * 0x14));
    temp_v0_3 = create_character_resource_context(*((s16 *) (((s8 *) temp_v0_2) + 0xD6)), *((s16 *) (((s8 *) temp_v0_2) + 0xD8)), *((s8 *) (((s8 *) (arg1 + (u32) arg0)) + 0x1D0C)), *((s32 *) (((s8 *) arg0) + 0x1350)), 0);
    if (temp_v0_3 != ((void *) 0))
    {
      *((s32 *) (((s8 *) arg0) + 0x1EF8)) = (s32) (*((s32 *) (((s8 *) temp_v0_3) + 0x20)));
      *((u8 **) (((s8 *) temp_v0) + 0x1DB8)) = temp_v0_3;
      var_s2 = *((s32 *) (((s8 *) arg0) + 0x1EF8));
    }
    else
    {
      var_s2 = 0;
    }
  }
  new_var2[1] = 0;
  temp_v1 = arg0 + (arg1 * 0x1C);
  new_var = temp_v1 + 0x1DF8;
  temp_v0 = (s32 *) (((s8 *) temp_v1) + 0x1DF8);
  if ((*((s32 *) (((s8 *) temp_v1) + 0x1E10))) != 0)
  {
    new_var2[1] = 0;
  }
  else
  {
    new_var = (s8 *) new_var;
    new_var = new_var + 0x14;
    if (((*temp_v0) != 0) || ((*((s32 *) new_var)) != 0))
    {
      new_var2[1] = 0;
    }
    else
    {
      new_var = temp_v1 + 0x1DF8;
      temp_a0 = *((s32 *) ((*((s32 *) (((s8 *) arg0) + 0x1CF8))) + new_var2[0]));
      if (temp_a0 != (-1))
      {
        new_var2[1] = queue_file_read_by_id(temp_a0, 0, 1);
        *((s32 *) (((s8 *) new_var) + 0x14)) = new_var2[1];
        *((s32 *) (((s8 *) arg0) + 0x1EF8)) = new_var2[1];
      }
    }
  }
  if (new_var2[1] != 0)
  {
    return new_var2[1];
  }
  return var_s2;
}




