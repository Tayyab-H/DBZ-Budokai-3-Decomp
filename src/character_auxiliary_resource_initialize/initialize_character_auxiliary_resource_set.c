#include "m2c_prelude.h"

M2C_UNK initialize_character_cloth_component_runtime();
M2C_UNK initialize_character_file_resource_record();
M2C_UNK initialize_character_resource_buffer();

void initialize_character_auxiliary_resource_set(s32 *arg0, s32 arg1, void *arg2)
{
  s32 var_s2;
  s8 *var_s1;
  s8 *var_s1_2;
  s8 *var_s1_3;
  s32 *new_var;
  unsigned char new_var3;
  s32 var_s0;
  char new_var4;
  s32 var_s0_3;
  s8 *new_var5;
  if (arg0 != ((void *) 0))
  {
    s32 new_var2;
    int var_s0_2;
    *((s32 *) (((s8 *) arg0) + 0x30)) = arg1;
    *((void **) (((s8 *) arg0) + 0x34)) = arg2;
    *((s8 *) (((s8 *) arg0) + 0x41)) = 1;
    var_s0 = 0;
    new_var = arg0;
    new_var5 = (s8 *) new_var;
    new_var3 = (*((s8 *) (new_var5 + 0x2C))) & 0xFFFF;
    new_var4 = new_var3 & 0xFFFF;
    if (0 < new_var4)
    {
      var_s1 = (s8 *) arg0;
      do
      {
        initialize_character_resource_buffer(*((s32 *) var_s1), arg1);
        var_s0 += 1;
        var_s1 += 4;
      }
      while (var_s0 < (*((s8 *) (new_var5 + 0x2C))));
    }
    var_s0_2 = 0;
    if (0 < (*((s8 *) (new_var5 + 0x2D))))
    {
      var_s2 = 0;
      var_s1_2 = new_var;
      do
      {
        initialize_character_file_resource_record(*((s32 *) (((s8 *) var_s1_2) + 0x20)), arg1, ((*((s32 *) (((s8 *) (*((void **) (new_var5 + 0x34)))) + 4))) + 0x40) + var_s2);
        var_s2 += 0x20;
        var_s0_2 += 1;
        var_s1_2 += 4;
      }
      while (var_s0_2 < (*((s8 *) (new_var5 + 0x2D))));
    }
    var_s0_3 = 0;
    if (0 < (*((s8 *) (((s8 *) new_var) + 0x2E))))
    {
      var_s1_3 = new_var;
      do
      {
        initialize_character_cloth_component_runtime(*((s32 *) (((s8 *) var_s1_3) + 0x28)), arg1, arg2);
        var_s0_3 += 1;
        var_s1_3 += 4;
      }
      while (var_s0_3 < (*((s8 *) (new_var5 + 0x2E))));
    }
    *((s8 *) (new_var5 + 0x40)) = 1;
    *((s32 *) (new_var5 + 0x3C)) = 0;
  }
}






