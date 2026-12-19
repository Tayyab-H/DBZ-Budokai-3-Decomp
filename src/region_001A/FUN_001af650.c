#include "m2c_prelude.h"

M2C_UNK release_file_request();
extern void *D_00470570;

void FUN_001af650(void)
{
  void *temp_a0;
  s8 *new_var3;
  void *new_var;
  new_var3 = (s8 *) (new_var = D_00470570);
  new_var = new_var3 + 0x8AA4;
  temp_a0 = *((void **) new_var);
  if (temp_a0 != ((void *) 0))
  {
    s8 *new_var2;
    new_var2 = (s8 *) D_00470570;
    *((void **) (new_var2 + 0x8AA4)) = (void *) (*((void **) (((s8 *) temp_a0) + 0x40)));
    *((s32 *) (new_var2 + 0x8AA0)) = (s32) (*((s32 *) (((s8 *) (*((void **) (new_var2 + 0x8AA4)))) + 0x50)));
    *((void **) (((s8 *) temp_a0) + 0x40)) = (void *) 0;
    release_file_request(temp_a0, 0);
  }
}


