#include "m2c_prelude.h"

void * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern u8 D_0046EA38[];
extern void *D_004708BC;

void FUN_0029cdf0(void)
{
  int new_var;
  void *new_var2;
  if (D_004708BC != ((void *) 0))
  {
    release_pool_block(D_004708BC);
  }
  D_004708BC = allocate_pool_block(0xE0, 0, D_0046EA38, 0x52);
  memset_001258f8(D_004708BC, 0, 0xE0);
  *((s32 *) (((s8 *) D_004708BC) + 0xD0)) = -1;
  *((s32 *) (((s8 *) (new_var2 = D_004708BC)) + 0)) = queue_file_read_by_id(0x107EB, 0, 1, (void *) (-1));
  *((s32 *) (((s8 *) D_004708BC) + 4)) = queue_file_read_by_id(0x107EC, new_var = 0, 1, new_var2);
}


