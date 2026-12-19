#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
s32 resource_descriptor_storage_size();
extern M2C_UNK D_00469338[];

u8 *create_character_file_resource_record(u8 *arg0)
{
  volatile struct { s32 sp40[4]; unsigned int sp50; s32 padding[4]; } descriptor;
  s8 *new_var;
  s32 temp_a0;
  s32 temp_s1;
  s32 temp_v0_2;
  u8 *temp_v0;
  if (arg0 == ((void *) 0))
  {
    return (void *) 0;
  }
  descriptor.sp50 = 0x10;
  temp_s1 = ((resource_descriptor_storage_size(&descriptor.sp40) + 0xF) & (~0xF)) + 0x30;
  temp_v0 = allocate_pool_block(temp_s1, 1, &(*D_00469338), 0x71);
  memset_001258f8(temp_v0, 0, temp_s1);
  *((u8 **) (((s8 *) temp_v0) + 0)) = (u8 *) (temp_v0 + 0x30);
  new_var = (s8 *) temp_v0;
  *((u8 **) (((s8 *) temp_v0) + 0xC)) = arg0;
  *((s32 *) (new_var + 0x2C)) = 0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x10));
  if (temp_a0 != (-1))
  {
    temp_v0_2 = queue_file_read_by_id(temp_a0, 0, 1);
    *((s32 *) (new_var + 0x28)) = temp_v0_2;
    *((s32 *) (new_var + 0x2C)) = temp_v0_2;
  }
  return temp_v0;
}

