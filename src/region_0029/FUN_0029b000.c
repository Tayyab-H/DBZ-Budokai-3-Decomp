#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046BBC0[];
extern u8 *D_004708B4;

void FUN_0029b000(s32 arg0)
{
  if (D_004708B4 != ((void *) 0))
  {
    release_pool_block(D_004708B4);
  }
  D_004708B4 = allocate_pool_block(0x1C8, 0, &(*D_0046BBC0), 0x5A);
  memset_001258f8(D_004708B4, 0, 0x1C8);
  *((s8 *) (D_004708B4 + 0x19C)) = arg0;
  *((s8 *) (D_004708B4 + 0x1B1)) = 0;
  *((s8 *) (D_004708B4 + 0x19D)) = 0;
  if (arg0 == 0)
  {
    *((s32 *) (D_004708B4 + 0)) = queue_file_read_by_id(0x107DC, 0, 1);
    *((s32 *) (D_004708B4 + 4)) = queue_file_read_by_id(0x107DD, 0, 1);
  }
  else
  {
    *((s32 *) (D_004708B4 + 0)) = queue_file_read_by_id(0x107DE, 0, 1);
    *((s32 *) (D_004708B4 + 4)) = queue_file_read_by_id(0x107DF, 0, 1);
  }
  *((s32 *) (D_004708B4 + 8)) = queue_file_read_by_id(0x107E3, 0, 1);
  *((s32 *) (D_004708B4 + 0xC)) = queue_file_read_by_id(0x107E4, 0, 1);
}
