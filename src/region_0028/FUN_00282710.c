#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_00281a40(u8 *);
void dispatch_registered_resource_format(s32);
void release_file_request(u8 *, s32);
void relocate_resource_graph(s32);
extern u8 *D_0047081C;
extern f32 D_004E0614[];
extern void FUN_00282620();

void FUN_00282710(u8 *arg0)
{
  s8 *new_var3[2];
  M2C_UNK *var_v1;
  u8 *temp_s1;
  new_var3[0] = D_0047081C;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  new_var3[1] = (s8 *) new_var3[0];
  if ((*((s32 *) (new_var3[1] + 0xC))) == 0)
  {
    if ((*((s16 *) (((s8 *) (*((u8 **) (new_var3[1] + 4)))) + 4))) == 3)
    {
      *((s32 *) (new_var3[1] + 8)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var3[1] + 0)))) + 0x54)));
      *((s32 *) (((s8 *) (*((u8 **) (new_var3[1] + 0)))) + 0x54)) = 0;
      release_file_request(*((u8 **) (new_var3[1] + 0)), 0);
      *((s32 *) (new_var3[1] + 0)) = 0;
      *((s32 *) (new_var3[1] + 0xC)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (new_var3[1] + 4)))) + 0x54)));
      *((s32 *) (((s8 *) (*((u8 **) (new_var3[1] + 4)))) + 0x54)) = 0;
      release_file_request(*((u8 **) (new_var3[1] + 4)), 0);
      *((u8 **) (new_var3[1] + 4)) = (void *) 0;
      relocate_resource_graph(*((s32 *) (new_var3[1] + 8)));
      dispatch_registered_resource_format(*((s32 *) (new_var3[1] + 0xC)));
      goto block_3;
    }
  }
  else
  {
    block_3:
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 0x15, 0);
    }
    FUN_00281a40(temp_s1);
    *((s8 *) (((s8 *) temp_s1) + 2)) = 1;
    *((s8 *) (((s8 *) temp_s1) + 8)) = 1;
    *((s32 *) (((s8 *) temp_s1) + 0xC)) = 0x41A00000;
    *((M2C_UNK **) (arg0 + 0x1C)) = (FUN_00282620 == 0) ? 0 : (M2C_UNK *) FUN_00282620;
  }
}
