#include "m2c_prelude.h"

M2C_UNK FUN_002a9930();
void * queue_file_read_path();
M2C_UNK release_file_request();
extern void FUN_002afb20();

s32 FUN_002afbc0(void *arg0, void *arg1)
{
  s8 *new_var;
  s8 *new_var2;
  void *temp_a0;
  void *new_var6;
  s32 new_var9;
  s8 *new_var3;
  s32 *new_var5;
  void *temp_s0;
  new_var = (s8 *) arg0;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg1) + 0x2C)))) + 4)));
  new_var2 = (s8 *) arg1;
  *((void **) (new_var + 0x18)) = (void *) 0;
  *((void **) (((s8 *) arg0) + 0x1C)) = queue_file_read_path((*((s32 *) (new_var2 + 0x20))) + (*((s32 *) (((s8 *) (*((void **) (new_var2 + 0x2C)))) + 0))), 0, 1);
  *((void (**)()) (((s8 *) arg0) + 0x10)) = FUN_002afb20;
  temp_s0 = *((void **) (new_var + 0x1C));
  new_var3 = (s8 *) (*((void **) (new_var + 0x1C)));
  new_var9 = *((s32 *) (((s8 *) (*((void **) (new_var2 + 0x2C)))) + 4));
  new_var5 = *((s32 **) (((s8 *) arg0) + 0));
  if ((*((s16 *) (new_var3 + 4))) != 3)
  {
    return 3;
  }
  *((void **) (new_var + 0x10)) = (void *) 0;
  new_var6 = *((void **) (((s8 *) temp_s0) + 0x40));
  FUN_002a9930(*new_var5, new_var9, new_var6, *((s32 *) (((s8 *) new_var6) + 0x50)));
  *((void **) (new_var3 + 0x40)) = (void *) 0;
  release_file_request(temp_s0, 0);
  temp_a0 = *((void **) (((s8 *) arg0) + 0x18));
  if (temp_a0 != ((void *) 0))
  {
    release_file_request(temp_a0, 0);
  }
  *((void **) (new_var + 0x18)) = (void *) 0;
  *((void **) (new_var + 0x1C)) = (void *) 0;
  return 1;
}

