#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_pool_block();
extern s32 D_0047062C;
extern M2C_UNK D_00511770[];
extern M2C_UNK D_0051C770[];
extern M2C_UNK D_0051CB70[];
extern M2C_UNK *D_0051CB94[];
extern M2C_UNK D_0051CC20[];
extern M2C_UNK *D_0051CC48[];

void cleanup_callback_record_registry(void)
{
  M2C_UNK *var_s0;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s8 *new_var;
  s32 temp_a0_4;
  var_s0 = D_0051CB94[0];
  if (var_s0 != (&(*D_0051CC20)))
  {
    do
    {
      new_var = var_s0;
      if (((*((s32 *) (((s8 *) new_var) + 0x20))) & 0x1800) == 0x1800)
      {
        temp_a0 = *((s32 *) (((s8 *) new_var) + 0x3C));
        if (temp_a0 != 0)
        {
          release_pool_block(temp_a0);
        }
      }
      new_var = (s8 *) new_var;
      if (((*((s32 *) (new_var + 0x20))) & 0x400) == 0x400)
      {
        temp_a0_2 = *((s32 *) (((s8 *) new_var) + 0x30));
        if (temp_a0_2 != 0)
        {
          release_pool_block(temp_a0_2);
        }
      }
      if (((*((s32 *) (new_var + 0x20))) & 0x4800) == 0x4800)
      {
        temp_a0_3 = *((s32 *) (new_var + 0x44));
        new_var = (s8 *) (new_var + 0x30);
        if (temp_a0_3 != 0)
        {
          release_pool_block(temp_a0_3);
        }
        temp_a0_4 = *((s32 *) (new_var + 0xC));
        if (temp_a0_4 != 0)
        {
          release_pool_block(temp_a0_4);
        }
      }
      var_s0 = *((M2C_UNK **) (((s8 *) var_s0) + 0x24));
    }
    while (var_s0 != (&(*D_0051CC20)));
  }
  D_0047062C = 0;
  memset_001258f8(&(*D_00511770), 0, 0xB000);
  memset_001258f8(&(*D_0051C770), 0, 0x400);
  memset_001258f8(&(*D_0051CB70), 0, 0xB0);
  memset_001258f8(&(*D_0051CC20), 0, 0xB0);
  D_0051CB94[0] = &(*D_0051CC20);
  D_0051CC48[0] = &(*D_0051CB70);
}

