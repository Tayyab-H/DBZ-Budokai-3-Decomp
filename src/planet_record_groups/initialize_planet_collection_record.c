#include "m2c_prelude.h"

s32 allocate_pool_block();
M2C_UNK initialize_planet_element_record();
M2C_UNK memset_001258f8();
extern M2C_UNK D_004698D8[];

void initialize_planet_collection_record(s32 arg0, u8 *arg1, u8 *arg2)
{
  s8 *new_var3;
  s32 var_s0;
  s32 var_s1;
  s8 *new_var2;
  s8 *new_var;
  s32 var_s2;
  *((s32 *) (((s8 *) arg2) + 0)) = arg0;
  *((u8 **) (((s8 *) arg2) + 4)) = arg1;
  var_s1 = (s32) (*((s32 *) (((s8 *) arg1) + 0x90)));
  *((s32 *) (((s8 *) arg2) + 8)) = var_s1;
  *((s32 *) ((new_var3 = (s8 *) arg2) + 0xC)) = allocate_pool_block((*((s32 *) (((s8 *) arg1) + 0x90))) << 5, 0, &(*D_004698D8), 0x624);
  new_var2 = (s8 *) arg1;
  memset_001258f8(*((s32 *) (new_var3 + 0xC)), 0, (*((s32 *) (new_var2 + 0x90))) << 5);
  new_var = new_var2;
  var_s2 = 0;
  var_s0 = *((s32 *) (new_var + 0x90));
  if (0 < var_s0)
  {
    var_s1 = (var_s1 = 0);
    var_s0 = 0;
    do
    {
      initialize_planet_element_record(*((s32 *) ((*((s32 *) (new_var + 0xA8))) + var_s0)), (*((s32 *) (new_var3 + 0xC))) + var_s1);
      var_s2 += 1;
      var_s1 += 0x20;
      var_s0 += 4;
    }
    while (var_s2 < (*((s32 *) (new_var + 0x90))));
  }
}


