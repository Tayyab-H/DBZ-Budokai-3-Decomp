#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_00470820;

void FUN_00283c20(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 var_s1;
  if (D_00470820 != ((void *) 0))
  {
    FUN_002b5ef0();
    retire_tcb_record(*((s32 *) (((s8 *) D_00470820) + 0x28)));
    temp_a0 = *((s32 *) (((s8 *) D_00470820) + 0x2C));
    if (temp_a0 != 0)
    {
      retire_tcb_record(temp_a0);
      temp_a0_2 = *((s32 *) (((s8 *) D_00470820) + 0x44));
      if (temp_a0_2 != 0)
      {
        set_record_word_0x38_to_minus_one(temp_a0_2);
      }
    }
    var_s1 = 0;
    ;
    temp_a0_2 = 0;
    do
    {
      temp_a0_3 = *((s32 *) (D_00470820 + temp_a0_2));
      if (temp_a0_3 != 0)
      {
        release_file_request(temp_a0_3, 0);
      }
      temp_a0_4 = *((s32 *) (((s8 *) (D_00470820 + temp_a0_2)) + 0x14));
      if (temp_a0_4 != 0)
      {
        release_file_work_reference(temp_a0_4);
      }
      var_s1 += 1;
      temp_a0_2 += 4;
    }
    while (var_s1 < 5);
    release_pool_block(D_00470820);
    D_00470820 = (void *) 0;
  }
}




