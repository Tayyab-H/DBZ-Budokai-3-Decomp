#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern void *D_0047096C;

void FUN_002f2500(void)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s8 *new_var;
  s32 temp_a0_3;
  void *temp_a0_4;
  void *temp_a0_5;
  void *temp_a0_6;
  void *temp_s0;
  void *temp_v0;
  new_var = D_0047096C;
  temp_s0 = new_var;
  if (temp_s0 != ((void *) 0))
  {
    *((s16 *) (((s8 *) temp_s0) + 0x1C)) = (s16) ((*((s16 *) (((s8 *) temp_s0) + 0x1C))) - 1);
    if ((*((s16 *) (((s8 *) temp_s0) + 0x1C))) == 0)
    {
      temp_v0 = *((void **) (new_var = (new_var = (s8 *) temp_s0) + 0x18));
      new_var = (void *) 0;
      if (temp_v0 != new_var)
      {
        release_pool_block(*((void **) (((s8 *) temp_v0) + 0x30)));
        new_var = (s16 *) temp_s0;
        retire_tcb_record(*((s32 *) (new_var + 0x18)));
      }
      ;
      new_var = (s8 *) temp_s0;
      if ((*((s32 *) (new_var + 0))) != 0)
      {
        release_file_request(*((s32 *) (new_var + 0)), 0);
      }
      temp_a0_2 = *((s32 *) (new_var + 4));
      if (temp_a0_2 != 0)
      {
        release_file_request(temp_a0_2, 0);
      }
      ;
      new_var = (s8 *) temp_s0;
      temp_s0 = new_var;
      if ((*((s32 *) (new_var + 8))) != 0)
      {
        release_file_request(*((s32 *) (new_var + 8)), 0);
      }
      temp_a0_4 = *((void **) (new_var + 0xC));
      ;
      if (temp_a0_4 != ((void *) 0))
      {
        release_pool_block(temp_a0_4);
        temp_s0 = new_var;
      }
      temp_a0_5 = *((void **) (new_var + 0x10));
      temp_s0 = new_var;
      if (temp_a0_5 != ((void *) 0))
      {
        release_pool_block(temp_a0_5);
        ;
      }
      temp_a0_6 = *((void **) (new_var + 0x14));
      if (temp_a0_6 != ((void *) 0))
      {
        release_pool_block(temp_a0_6);
      }
      release_pool_block(temp_s0);
      D_0047096C = new_var;
      D_0047096C = 0;
      FUN_002b5ef0();
    }
  }
}

















