#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 character_cloth_grid_storage_size();
u8 * initialize_character_cloth_grid();
M2C_UNK memset_001258f8();
extern M2C_UNK D_00469370[];

u8 *create_character_cloth_component(u8 *arg0)
{
  f32 temp_f0;
  s32 temp_s2;
  s8 *new_var2;
  s32 var_a1;
  s8 *new_var3[2];
  u8 *temp_v0;
  s16 *temp_v0_2;
  s8 *new_var;
  if (arg0 == ((void *) 0))
  {
    return (void *) 0;
  }
  temp_s2 = character_cloth_grid_storage_size(*((s16 *) (((s8 *) arg0) + 6)), *((s32 *) (((s8 *) arg0) + 8)), *((s16 *) (((s8 *) arg0) + 4))) + 0x80;
  new_var = (s8 *) arg0;
  temp_v0 = allocate_pool_block(temp_s2, 1, &(*D_00469370), 0x84);
  memset_001258f8(temp_v0, 0, temp_s2);
  *((u8 **) (((s8 *) temp_v0) + 0x68)) = arg0;
  temp_v0_2 = (s32 *) (new_var + 6);
  *((u8 **) (((s8 *) temp_v0) + 0)) = initialize_character_cloth_grid(*temp_v0_2, *((s32 *) (new_var + 8)), *((s16 *) (new_var + 4)), temp_v0 + 0x80);
  *((s32 *) (((s8 *) temp_v0) + 4)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_v0) + 0)))) + 0x7C)));
  *((s32 *) (((s8 *) temp_v0) + 0x64)) = (s32) (*((s16 *) (new_var + 4)));
  *((s32 *) (((s8 *) temp_v0) + 0x48)) = (s32) (*((s16 *) (new_var + 6)));
  new_var3[0] = *((u8 **) (((s8 *) temp_v0) + 0));
  new_var2 = (s8 *) new_var3[0];
  *((s32 *) (((s8 *) new_var3[0]) + 0x60)) = (s32) (*((s16 *) (new_var + 0)));
  *((s32 *) (((s8 *) new_var3[0]) + 0x64)) = (s32) (*((s16 *) (new_var + 2)));
  *((f32 *) (((s8 *) new_var3[0]) + 0x40)) = (f32) (*((f32 *) (new_var + 0x10)));
  *((f32 *) (new_var2 + 0x44)) = (f32) (*((f32 *) (new_var + 0x14)));
  new_var3[1] = new_var2 + 0xC;
  *((f32 *) (new_var2 + 0x48)) = (f32) (*((f32 *) (new_var + 0x18)));
  *((f32 *) (new_var2 + 0x4C)) = (f32) (*((f32 *) (new_var + 0x1C)));
  *((s16 *) (((s8 *) new_var3[0]) + 0x68)) = (s16) (*((s32 *) (new_var + 0xC)));
  *((s32 *) (((s8 *) new_var3[0]) + 0)) = 0;
  *((f32 *) (((s8 *) new_var3[0]) + 4)) = (f32) ((-0.027222225f) * (*((f32 *) (new_var2 + 0x40))));
  *((s32 *) (((s8 *) new_var3[0]) + 8)) = 0;
  *((s32 *) new_var3[1]) = 0x3F800000;
  var_a1 = 0;
  if (0 < (*((s16 *) (new_var + 4))))
  {
    temp_s2 = 0;
    new_var3[1] = arg0;
    do
    {
      temp_v0_2 = (unsigned char *) ((*((s32 *) (new_var2 + 0x7C))) + temp_s2);
      temp_f0 = *((f32 *) (((s8 *) new_var3[1]) + 0xDC));
      var_a1 += 1;
      *((f32 *) (((s8 *) temp_v0_2) + 0x30)) = temp_f0;
      temp_s2 += 0x40;
      new_var3[1] += 0x20;
      *((f32 *) (((s8 *) temp_v0_2) + 0x34)) = (f32) (temp_f0 * temp_f0);
    }
    while (var_a1 < (*((s16 *) (new_var + 4))));
  }
  return temp_v0;
  *((f32 *) (((s8 *) new_var3[0]) + 0x48)) = (f32) (*((f32 *) (new_var + 0x18)));
}





