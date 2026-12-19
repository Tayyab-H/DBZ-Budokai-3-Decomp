#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
s32 get_resource_header_entry();
M2C_UNK release_file_request();
extern u8 *D_00470570;

void FUN_001af6c0(void)
{
  u8 *new_var3;
  u8 *temp_s0;
  void *temp_s1;
  s32 *new_var;
  unsigned char new_var2;
  u8 *var_s1;
  temp_s1 = *((void **) (((s8 *) D_00470570) + 0x82C));
  new_var3 = D_00470570;
  temp_s0 = new_var3 + 0x810;
  if (temp_s1 != ((void *) 0))
  {
    s32 var_s2;
    new_var = (s32 *) (((s8 *) new_var3) + 0x810);
    *((void **) (((s8 *) temp_s0) + 0x1C)) = (void *) (*((void **) (((s8 *) temp_s1) + 0x40)));
    *new_var = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) temp_s1) + 0x40)))) + 0x50)));
    new_var2 = 0x40;
    dispatch_registered_resource_format(*new_var);
    *((void **) (((s8 *) temp_s1) + new_var2)) = (void *) 0;
    release_file_request(temp_s1, 0);
    var_s2 = 0;
    var_s1 = temp_s0;
    do
    {
      *((s32 *) (((s8 *) var_s1) + 4)) = get_resource_header_entry(*new_var, var_s2);
      dispatch_registered_resource_format(*((s32 *) (((s8 *) var_s1) + 4)));
      var_s2 += 1;
      var_s1 += 4;
    }
    while (var_s2 < 2);
    *((s32 *) (((s8 *) temp_s0) + 0xC)) = get_resource_header_entry(*new_var, 2);
    dispatch_registered_resource_format(*((s32 *) (((s8 *) temp_s0) + 0xC)));
    *((s32 *) (((s8 *) temp_s0) + 0x14)) = get_resource_header_entry(*new_var, 4);
    dispatch_registered_resource_format(*((s32 *) (((s8 *) temp_s0) + 0x14)));
    *((s32 *) (((s8 *) temp_s0) + 0x18)) = get_resource_header_entry(*((s32 *) (((s8 *) new_var3) + 0x810)), 5);
  }
}

