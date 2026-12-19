#include "m2c_prelude.h"

M2C_UNK FUN_0029ea20();
M2C_UNK FUN_0029ec40();
M2C_UNK release_pool_block();
extern void *D_004708CC;

void FUN_002a11f0(void)
{
  s32 new_var3[2];
  void **new_var2;
  void *temp_a0;
  void *temp_a0_2;
  s8 *new_var;
  void *temp_s2;
  temp_s2 = D_004708CC;
  if (D_004708CC != ((void *) 0))
  {
    if ((*((s32 *) (((s8 *) D_004708CC) + 0x44))) != 0)
    {
      new_var = (s8 *) temp_s2;
      new_var3[0] = 0;
      if (0 < (*((s32 *) (new_var + 0))))
      {
        new_var3[1] = 0;
        do
        {
          temp_a0 = *((void **) (((u8 *) (*((void **) (new_var + 0x44)))) + new_var3[1]));
          if (temp_a0 != ((void *) 0))
          {
            release_pool_block(temp_a0);
            *((void **) (((u8 *) (*((void **) (new_var + 0x44)))) + new_var3[1])) = 0;
          }
          new_var3[0] += 1;
          new_var3[1] += 4;
        }
        while (new_var3[0] < (*((s32 *) (new_var + 0))));
        ;
      }
      release_pool_block(*((void **) (new_var + 0x44)));
      *((void **) (new_var + 0x44)) = (void *) 0;
      temp_a0_2 = *((void **) (new_var + 0x50));
      if (temp_a0_2 != ((void *) 0))
      {
        release_pool_block(temp_a0_2);
        *((void **) (new_var + 0x50)) = (void *) 0;
      }
    }
    FUN_0029ec40();
    FUN_0029ea20();
    if (D_004708CC != ((void *) 0))
    {
      release_pool_block(D_004708CC);
      D_004708CC = (void *) 0;
    }
  }
}




