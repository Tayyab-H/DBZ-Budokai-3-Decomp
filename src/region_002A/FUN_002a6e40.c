#include "m2c_prelude.h"

M2C_UNK FUN_002a1410();
M2C_UNK FUN_002a1430();
s32 queue_file_read_by_id();
M2C_UNK release_file_request();
extern u8 *D_004708D0;
extern s16 D_004E05F8[];
extern void FUN_002a6210();
extern void FUN_002a6db0();

void FUN_002a6e40(u8 *arg0)
{
  void (*var_v1)();
  void (*var_v1_2)();
  s32 temp_a0_2;
  s64 temp_v1;
  s32 var_a1;
  s8 *new_var;
  u8 *temp_a0;
  u8 *temp_a2;
  u8 *temp_a2_2;
  u8 *temp_s0;
  u8 *temp_v0;
  u8 **new_var2;
  temp_s0 = D_004708D0;
  temp_a0 = *((u8 **) (((s8 *) temp_s0) + 0x18));
  if ((*((s16 *) (((s8 *) temp_a0) + 4))) == 3)
  {
    *((u8 **) (((s8 *) temp_s0) + 0x18)) = (u8 *) (*((u8 **) (((s8 *) temp_a0) + 0x40)));
    *((u8 **) (((s8 *) temp_s0) + 0x1C)) = (u8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_a0) + 0x40)))) + 0x50)));
    temp_v1 = ((*((s32 *) (((s8 *) temp_s0) + 0x14))) & 0x7FFF) * 8;
    new_var = (s8 *) temp_s0;
    *((s32 *) (new_var + 0x20)) = (s32) (*((s8 *) (((s8 *) (*((u8 **) (new_var + 0x1C)))) + 4)));
    temp_s0 = new_var;
    temp_a2 = *((u8 **) (temp_s0 + 0x1C));
    *((u8 **) (temp_s0 + 0x24)) = (u8 *) (temp_a2 + (*((s32 *) (((s8 *) temp_a2) + 8))));
    temp_a2_2 = *((u8 **) (temp_s0 + 0x1C));
    *((u8 **) (temp_s0 + 0x28)) = (u8 *) (temp_a2_2 + (*((s32 *) (((s8 *) temp_a2_2) + 0xC))));
    *((s32 **) (temp_s0 + 0x2C)) = (s32 *) ((*((u8 **) (temp_s0 + 0x24))) + temp_v1);
    *((s32 *) (temp_s0 + 0x30)) = (s32) (*((s32 *) (((s8 *) (((s32) temp_v1) + (*((s32 *) (temp_s0 + 0x24))))) + 4)));
    *((u8 **) (temp_s0 + 0x34)) = (u8 *) ((*((u8 **) (temp_s0 + 0x28))) + (*(*((s32 **) (temp_s0 + 0x2C)))));
    *((u8 **) (((s8 *) temp_a0) + 0x40)) = (void *) 0;
    release_file_request(temp_a0, 0, temp_a2_2);
    temp_v0 = *((u8 **) (temp_s0 + 0x34));
    FUN_002a1430(*((s32 *) (((s8 *) temp_v0) + 0)), *((s32 *) (((s8 *) temp_v0) + 4)), *((s32 *) (((s8 *) temp_v0) + 8)), *((s32 *) (((s8 *) temp_v0) + 0xC)));
    FUN_002a1410(*D_004E05F8);
    *((u8 **) (temp_s0 + 0x34)) = (u8 *) ((*((u8 **) (temp_s0 + 0x34))) + 0x10);
    var_a1 = 0;
    if ((*((s32 *) (((s8 *) D_004708D0) + 0x10))) == 1)
    {
      var_a1 = 1;
    }
    if (var_a1 == 0)
    {
      *((u8 **) (temp_s0 + 0x34)) = (u8 *) ((*((u8 **) (temp_s0 + 0x34))) + 8);
      temp_a0_2 = *((s32 *) (((s8 *) (*((u8 **) (temp_s0 + 0x34)))) + 0));
      if (temp_a0_2 != 0)
      {
        *((s32 *) (temp_s0 + 0x38)) = queue_file_read_by_id(temp_a0_2, 0, 1);
        temp_a2 = *((u8 **) (temp_s0 + 8));
        *((void **) (temp_a2 + 0x1C)) = (FUN_002a6db0 == 0) ? 0 : (FUN_002a6db0);
      }
    }
    else
    {
      *((u8 **) (temp_s0 + 0x34)) = (*((u8 **) (temp_s0 + 0x34))) - 4;
      *((s32 *) (temp_s0 + 0xD4)) = 0;
      *((void **) (arg0 + 0x1C)) = (FUN_002a6210 == 0) ? 0 : (FUN_002a6210);
    }
  }
}









