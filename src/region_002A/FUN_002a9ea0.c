#include "m2c_prelude.h"

s32 create_motion_object();
M2C_UNK dispatch_registered_resource_format();
s32 initialize_resource_descriptor();
M2C_UNK initialize_resource_mapping_storage();
M2C_UNK populate_object_resource_match_indices();
M2C_UNK populate_resource_mapping_matches();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern M2C_UNK D_005ABA80[];

void FUN_002a9ea0(u32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  u8 *p;
  s32 new_var[2];
  u8 *r;
  s32 i;
  u8 *q;
  p = (((u8 *) D_005ABA80) + (arg0 * 0x8380)) + (arg1 * 0x20E0);
  new_var[1] = *((s32 *) (p + 4));
  if (new_var[1])
  {
    release_file_work_reference(new_var[1]);
    *((s32 *) (p + 4)) = 0;
    *((s32 *) (p + 0x20)) = 0;
  }
  new_var[1] = *((s32 *) p);
  if (new_var[1])
  {
    release_file_work_reference(new_var[1]);
  }
  new_var[1] = *((s32 *) (p + 0x38));
  if (new_var[1])
  {
    release_pool_block(new_var[1]);
  }
  new_var[1] = *((s32 *) (p + 0x3C));
  if (new_var[1])
  {
    release_pool_block(new_var[1]);
    *((s32 *) (p + 0x3C)) = 0;
  }
  *((s32 *) p) = arg2;
  *((s32 *) (p + 0x1C)) = arg3;
  dispatch_registered_resource_format(arg3);
  *((s32 *) (p + 0x38)) = initialize_resource_descriptor(arg3, 0);
  i = 0;
  q = p;
  loop_9:
  if ((*((s32 *) (q + 0xC))) == 0)
  {
    i++;
    q += 4;
    if (i < 2)
    {
      goto loop_9;
    }
  }

  if (i != 2)
  {
    *((s32 *) (p + 0x3C)) = create_motion_object(*((s32 *) (p + 0x38)), 0, 0);
    new_var[0] = 0;
    r = p;
    do
    {
      new_var[1] = *((s32 *) (r + 0x28));
      if (new_var[1])
      {
        populate_object_resource_match_indices(*((s32 *) (p + 0x3C)), new_var[0], new_var[1]);
      }
      new_var[0]++;
      r += 4;
    }
    while (new_var[0] < 2);
    *((s8 *) (p + 0x20A0)) = 0;
    *((s32 *) (p + 0x208C)) = 0;
  }
  *((s32 *) (p + 0x2094)) = 0;
  initialize_resource_mapping_storage(p + 0x40, *((s32 *) (p + 0x38)));
  new_var[0] = 0;
  r = p;
  do
  {
    new_var[1] = *((s32 *) (r + 0x30));
    if (new_var[1])
    {
      populate_resource_mapping_matches(p + 0x40, new_var[0], new_var[1]);
    }
    new_var[0]++;
    r += 4;
  }
  while (new_var[0] < 2);
}

