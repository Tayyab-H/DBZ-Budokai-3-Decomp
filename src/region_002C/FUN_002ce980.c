#include "m2c_prelude.h"

M2C_UNK FUN_001f3d80();
M2C_UNK FUN_001f3df0();
M2C_UNK FUN_001f5a70();
M2C_UNK memcpy_00125740();
M2C_UNK prepare_resource_transform_matrix();
M2C_UNK process_resource_transform_object();
M2C_UNK process_transform_matrix_descriptor();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern M2C_UNK D_00495718[];
extern M2C_UNK D_00495758[];
extern s32 *D_0051CD00[4];

void FUN_002ce980(u8 *arg0)
{
  s32 *temp_s1_2;
  s32 temp_s1;
  s8 *new_var;
  u8 *temp_s2;
  new_var = (s8 *) arg0;
  temp_s1 = ((s32 *) D_0051CD00[0])[7];
  temp_s1_2 = (s32 *) (new_var + 0x30);
  temp_s2 = ((u8 *) arg0) + 0x30;
  if ((*temp_s1_2) != 0)
  {
    memcpy_00125740(&(*D_00495718), temp_s2 + 0x10, 0x10);
    memcpy_00125740(&(*D_00495758), temp_s2 + 0x20, 0x10);
  }
  if (temp_s1 != 0)
  {
    D_00470238 = 0;
    set_resource_translation_context(temp_s1, 0x02001000);
  }
  FUN_001f5a70(*((u8 **) (((s8 *) arg0) + 0x10)));
  temp_s1_2 = *((s32 **) (((s8 *) (*((u8 **) (new_var + 0x10)))) + 8));
  FUN_001f3df0(arg0);
  if (temp_s1_2 != ((u8 *) 0))
  {
    prepare_resource_transform_matrix(*temp_s1_2);
    process_resource_transform_object(*temp_s1_2);
  }
  else
  {
    process_transform_matrix_descriptor(*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x10)))) + 4)));
  }
  FUN_001f3d80(arg0);
}



