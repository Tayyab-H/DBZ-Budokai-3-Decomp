#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046B4B0[];
extern u8 *D_004707F8;

void FUN_0026fe40(void)
{
  s32 *q;
  s32 *new_var4;
  u8 *new_var2;
  s8 *p;
  s32 *new_var3;
  u8 *new_var;
  if (D_004707F8 != ((u8 *) 0))
  {
    release_pool_block(D_004707F8);
  }
  D_004707F8 = allocate_pool_block(0x190, 0, D_0046B4B0, 0x37);
  memset_001258f8(D_004707F8, 0, 0x190);
  *((s32 *) (D_004707F8 + 0)) = queue_file_read_by_id(0x107EF, 0, 1);
  *((s32 *) (D_004707F8 + 4)) = queue_file_read_by_id(0x107F0, 0, 1);
  *((s32 *) (D_004707F8 + 0x40)) = 0;
  new_var3 = (s32 *) (D_004707F8 + 0x70);
  new_var4 = new_var3;
  *new_var4 = 2;
  q = (s32 *) (D_004707F8 + 0xAC);
  *q = 1;
  p = (s8 *) D_004707F8;
  new_var2 = q;
  *((s32 *) (p + 0xD0)) = 9;
  *((s32 *) (p + 0xD8)) = 0x3E8;
  q = (s32 *) (D_004707F8 + 0x100);
  *q = 0xA;
  q = (s32 *) (D_004707F8 + 0x130);
  *q = 0xD;
  *((s32 *) (D_004707F8 + 0x160)) = 0x11;
}




