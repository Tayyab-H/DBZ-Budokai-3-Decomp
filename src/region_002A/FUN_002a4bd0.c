#include "m2c_prelude.h"
extern void FUN_002afca0(void *);
extern void FUN_002a4ad0();
extern void release_file_request(void *, s32);
extern void release_file_work_reference(void *);
extern u8 D_005AB610[];

s32 FUN_002a4bd0(u8 *arg0, u8 *arg1)
{
  s32 new_var2[2];
  u8 *request;
  u8 *work;
  s32 value;
  u8 *entry;
  u8 *old;
  s32 *group_ptr;
  u8 *new_var;
  *((s32 *) arg1) = *((s32 *) ((*((u8 **) (arg1 + 0x2C))) + 4));
  *((u8 **) (arg0 + 0x18)) = 0;
  FUN_002afca0(arg0 + 0x1C);
  *((void (**)(void)) (arg0 + 0x10)) = FUN_002a4ad0;
  new_var2[0] = *((s32 *) ((*((u8 **) (arg1 + 0x2C))) + 4));
  request = *((u8 **) (arg0 + 0x1C));
  group_ptr = *((s32 **) arg0);
  if ((*((s16 *) (request + 4))) != 3)
  {
    return 3;
  }
  *((u8 **) (arg0 + 0x10)) = 0;
  new_var2[1] = *group_ptr;
  new_var = *((u8 **) (request + 0x40));
  work = new_var;
  entry = ((new_var2[0] * 3) << 3) + (D_005AB610 + (new_var2[1] * 0xF0));
  old = *((u8 **) entry);
  value = *((s32 *) (work + 0x50));
  if (old != 0)
  {
    release_file_work_reference(old);
    *((u8 **) entry) = 0;
  }
  *((u8 **) entry) = work;
  *((s32 *) (entry + 4)) = value;
  *((u8 **) (request + 0x40)) = 0;
  release_file_request(request, 0);
  if ((*((u8 **) (arg0 + 0x18))) != 0)
  {
    release_file_request(*((u8 **) (arg0 + 0x18)), 0);
  }
  *((u8 **) (arg0 + 0x18)) = 0;
  *((u8 **) (arg0 + 0x1C)) = 0;
  return 1;
}


