#include "m2c_prelude.h"

M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
extern s8 D_00457440[];
extern s8 D_00457441[];
extern s8 D_00457442[];
extern s8 D_00457443[];
extern u8 *D_00470958;

void FUN_002eb560(void)
{
  s8 *new_var3;
  u8 *temp_a0;
  s8 *new_var;
  u8 *temp_a1;
  u8 *temp_a1_2;
  u8 *new_var2;
  u8 *temp_a1_3;
  u8 *temp_a3;
  s32 *temp_s0;
  u8 *temp_s1;
  u8 *temp_s1_2;
  u8 *temp_s1_3;
  u8 *temp_t0;
  u8 *temp_t0_2;
  u8 *temp_t0_3;
  u8 *temp_v1;
  temp_s0 = D_00470958;
  new_var3 = (s8 *) temp_s0;
  if (temp_s0 != ((void *) 0))
  {
    temp_s1 = *((u8 **) (((s8 *) (new_var2 = temp_s0)) + 0x5C));
    if (temp_s1 != ((void *) 0))
    {
      *((u8 **) (((s8 *) new_var2) + 0x5C)) = (u8 *) (*((u8 **) (((s8 *) temp_s1) + 0x40)));
      *((u8 **) (((s8 *) new_var2) + 0x50)) = (u8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s1) + 0x40)))) + 0x50)));
      dispatch_registered_resource_format(*((u8 **) (((s8 *) new_var2) + 0x50)));
      *((u8 **) ((temp_v1 = (s8 *) temp_s1) + 0x40)) = (void *) 0;
      release_file_request(temp_s1, 0);
    }
    temp_s1_2 = *((u8 **) (new_var3 + 0x60));
    if (temp_s1_2 != ((void *) 0))
    {
      *((u8 **) (new_var3 + 0x60)) = (u8 *) (*((u8 **) (((s8 *) temp_s1_2) + 0x40)));
      temp_a0 = (s8 *) temp_s1_2;
      *((u8 **) (((s8 *) new_var2) + 0x54)) = (u8 *) (*((u8 **) (((s8 *) (*((u8 **) (temp_a0 + 0x40)))) + 0x50)));
      dispatch_registered_resource_format(*((u8 **) (new_var3 + 0x54)));
      *((u8 **) (temp_a0 + 0x40)) = (void *) 0;
      release_file_request(temp_s1_2, 0);
    }
    temp_s1_3 = *((u8 **) (new_var3 + 0x64));
    new_var = (s8 *) temp_s1_3;
    if (temp_s1_3 != ((void *) 0))
    {
      *((u8 **) (new_var2 + 0x64)) = (u8 *) (*((u8 **) (((s8 *) temp_s1_3) + 0x40)));
      *((u8 **) (((s8 *) new_var2) + 0x58)) = (u8 *) (*((u8 **) (((s8 *) (*((u8 **) (new_var + 0x40)))) + 0x50)));
      dispatch_registered_resource_format(*((u8 **) (((s8 *) new_var2) + 0x58)));
      *((u8 **) (new_var + 0x40)) = (void *) 0;
      release_file_request(temp_s1_3, 0);
    }
    temp_v1 = *((u8 **) (((s8 *) temp_s0) + 0x50));
    temp_t0 = *((u8 **) (((s8 *) new_var2) + 0x54));
    temp_a1 = temp_t0 + (*((s32 *) (((u8 *) ((*((u32 *) (((s8 *) temp_t0) + 0x14))) + (u32) temp_t0)) + (((*(*((s32 **) (((s8 *) (*((u8 **) (((s8 *) (*((s32 *) ((*((s32 *) (((s8 *) temp_v1) + 0x1C))) + ((*D_00457440) * 4))))) + 8)))) + 0x14)))) - (*((s32 *) (((s8 *) temp_t0) + 0x18)))) * 4))));
    *((s32 *) (((s8 *) temp_s0) + 0x28)) = (s32) (*((s16 *) (((s8 *) temp_a1) + 0x10)));
    *((s32 *) (((s8 *) new_var2) + 0x38)) = (s32) (*((s16 *) (((s8 *) temp_a1) + 0x12)));
    temp_t0_2 = *((u8 **) (((s8 *) temp_s0) + 0x54));
    temp_a1_2 = temp_t0_2 + (*((s32 *) (((u8 *) ((*((u32 *) (((s8 *) temp_t0_2) + 0x14))) + (u32) temp_t0_2)) + (((*(*((s32 **) (((s8 *) (*((u8 **) (((s8 *) (*((s32 *) ((*((s32 *) (((s8 *) temp_v1) + 0x1C))) + ((*D_00457441) * 4))))) + 8)))) + 0x14)))) - (*((s32 *) (((s8 *) temp_t0_2) + 0x18)))) * 4))));
    *((s32 *) (((s8 *) temp_s0) + 0x2C)) = (s32) (*((s16 *) (((s8 *) temp_a1_2) + 0x10)));
    *((s32 *) (((s8 *) new_var2) + 0x3C)) = (s32) (*((s16 *) (((s8 *) temp_a1_2) + 0x12)));
    temp_t0_3 = *((u8 **) (((s8 *) new_var2) + 0x54));
    temp_a1_3 = temp_t0_3 + (*((s32 *) (((u8 *) ((*((u32 *) (((s8 *) temp_t0_3) + 0x14))) + (u32) temp_t0_3)) + (((*(*((s32 **) (((s8 *) (*((u8 **) (((s8 *) (*((s32 *) ((*((s32 *) (((s8 *) temp_v1) + 0x1C))) + ((*D_00457442) * 4))))) + 8)))) + 0x14)))) - (*((s32 *) (((s8 *) temp_t0_3) + 0x18)))) * 4))));
    *((s32 *) (((s8 *) new_var2) + 0x30)) = (s32) (*((s16 *) (((s8 *) temp_a1_3) + 0x10)));
    *((s32 *) (((s8 *) new_var2) + 0x40)) = (s32) (*((s16 *) (((s8 *) temp_a1_3) + 0x12)));
    temp_a3 = *((u8 **) (((s8 *) new_var2) + 0x54));
    temp_a0 = temp_a3 + (*((s32 *) (((u8 *) ((*((u32 *) (((s8 *) temp_a3) + 0x14))) + (u32) temp_a3)) + (((*(*((s32 **) (((s8 *) (*((u8 **) (((s8 *) (*((s32 *) ((*((s32 *) (((s8 *) temp_v1) + 0x1C))) + ((*D_00457443) * 4))))) + 8)))) + 0x14)))) - (*((s32 *) (((s8 *) temp_a3) + 0x18)))) * 4))));
    *((s32 *) (((s8 *) new_var2) + 0x34)) = (s32) (*((s16 *) (((s8 *) temp_a0) + 0x10)));
    *((s32 *) (((s8 *) new_var2) + 0x44)) = (s32) (*((s16 *) (((s8 *) temp_a0) + 0x12)));
  }
}

