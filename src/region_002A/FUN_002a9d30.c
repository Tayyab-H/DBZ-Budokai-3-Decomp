#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
struct MotionFactoryDescriptor;
struct MotionObject;
void *initialize_motion_object(struct MotionFactoryDescriptor *, u32, struct MotionObject *);
M2C_UNK populate_object_resource_match_indices();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern M2C_UNK D_005ABA80[];

void FUN_002a9d30(s32 arg0, s32 arg1, u32 arg2, s32 arg3)
{
  s32 temp_a0;
  s8 *new_var;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a2;
  s32 var_a1;
  s32 var_s1;
  u8 *temp_s0;
  u8 *var_a0;
  u8 *var_s2;
  temp_s0 = (arg1 * 0x20E0) + ((&(*(var_a0 = D_005ABA80))) + (arg0 * 0x8380));
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 4));
  if (temp_a0 != 0)
  {
    release_file_work_reference(temp_a0);
  }
  var_s1 = *((s32 *) (((s8 *) temp_s0) + 0));
  var_s2 = (s8 *) temp_s0;
  temp_a0_2 = var_s1;
  if (temp_a0_2 != 0)
  {
    release_file_work_reference(temp_a0_2);
    *((s32 *) (((s8 *) temp_s0) + 0)) = 0;
    *((s32 *) (var_s2 + 0x1C)) = 0;
  }
  temp_a0_3 = *((s32 *) (var_s2 + 0x38));
  if (temp_a0_3 != 0)
  {
    release_pool_block(temp_a0_3);
    *((s32 *) (var_s2 + 0x38)) = 0;
  }
  temp_a0_4 = *((s32 *) (var_s2 + 0x3C));
  if (temp_a0_4 != 0)
  {
    release_pool_block(temp_a0_4);
    *((s32 *) (((s8 *) temp_s0) + 0x3C)) = 0;
  }
  *((s32 *) (var_s2 + 4)) = arg2;
  *((s32 *) (var_s2 + 0x20)) = arg3;
  dispatch_registered_resource_format(arg3);
  var_a1 = 0;
  var_a0 = temp_s0;
  loop_9:
  if ((*((s32 *) (((s8 *) var_a0) + 0xC))) == 0)
  {
    var_a1 += 1;
    var_a0 += 4;
    if (var_a1 >= 0x10)
    {
    }
    else
    {
      goto loop_9;
    }
  }

  if (var_a1 != 0x10)
  {
    *((s32 *) (((s8 *) temp_s0) + 0x3C)) = (s32)initialize_motion_object((struct MotionFactoryDescriptor *)arg3, 0, 0);
    var_s1 = 0;
    var_s2 = temp_s0;
    new_var = (s8 *) var_s2;
    do
    {
      temp_a2 = *((s32 *) (new_var + 0x28));
      if (temp_a2 != 0)
      {
        populate_object_resource_match_indices(*((s32 *) (temp_s0 + 0x3C)), var_s1, temp_a2);
      }
      var_s1 += 1;
      new_var += 4;
    }
    while (var_s1 < 0x10);
    *((s8 *) (var_s2 + 0x20A0)) = 0;
    *((s32 *) (var_s2 + 0x208C)) = 0;
  }
  *((s32 *) (var_s2 + 0x2094)) = 0;
}







