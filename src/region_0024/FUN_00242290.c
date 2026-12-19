#include "m2c_prelude.h"

u8 * FUN_00240f40();
M2C_UNK FUN_00241d60();
M2C_UNK FUN_00243600();
s32 create_ordered_resource_record_for_descriptor();
M2C_UNK memset_001258f8();
extern u8 *D_0046FE44;
extern u8 *D_0046FE48;
extern s32 D_00470570;

void FUN_00242290(void)
{
  s32 spA0;
  s32 var_s4;
  s8 *new_var3;
  struct 
  {
    s32 resource;
    s32 offset;
  } counters;
  u8 *temp_a0;
  s32 *new_var2;
  u8 *temp_fp;
  u8 *new_var;
  u8 *temp_s2;
  s32 var_s1;
  u8 *temp_s3;
  u8 *temp_s6;
  u8 *temp_s7;
  u8 *temp_v0;
  u8 *new_var5;
  u8 *temp_v1;
  u8 *temp_v1_3;
  ;
  new_var = D_0046FE44;
  var_s1 = 0;
  var_s4 = 0;
  if (var_s4 < (*((s16 *) (((s8 *) D_0046FE44) + 0x102))))
  {
    spA0 = 0;
    var_s1 = 0;
    counters.resource = 0x03006000;
    counters.offset = 0;
    do
    {
      temp_s3 = new_var + spA0;
      temp_s2 = D_0046FE48 + var_s1;
      temp_s6 = FUN_00240f40(var_s4, 0);
      temp_s7 = FUN_00240f40(var_s4, 1);
      new_var5 = FUN_00240f40(var_s4, 2);
      temp_fp = new_var5;
      temp_v0 = FUN_00240f40(var_s4, 3);
      *((s32 *) (((s8 *) temp_s6) + 0x24)) = 0;
      *((s32 *) (((s8 *) temp_s7) + 0x24)) = 0;
      *((s32 *) (((s8 *) temp_v0) + 0x24)) = 0;
      *((s32 *) (((s8 *) temp_fp) + 0x24)) = 0;
      temp_v1 = D_0046FE48 + var_s1;
      *((s32 *) (((s8 *) temp_s2) + 0x194)) = (s32) (*((s32 *) (((s8 *) (temp_v1 + ((*((s32 *) (((s8 *) temp_v1) + 0xC))) * 4))) + 0x14)));
      new_var2 = (s32 *) (((s8 *) (D_0046FE48 + var_s1)) + 0x19C);
      temp_v1 = D_0046FE48 + var_s1;
      *((s32 *) (((s8 *) temp_s2) + 0x198)) = (s32) (*((s32 *) (((s8 *) (temp_v1 + ((*((s32 *) (((s8 *) temp_v1) + 0xC))) * 4))) + 0xFC)));
      *((s32 *) (temp_s2 + 0x19C)) = counters.resource;
      memset_001258f8(temp_s3, 0, 0x80);
      *((s32 *) (((s8 *) temp_s3) + 0)) = 0;
      *((s32 *) (((s8 *) temp_s3) + 4)) = 0x3F800000;
      *((s32 *) ((new_var3 = (s8 *) temp_s3) + 8)) = 0;
      *((s32 *) (((s8 *) temp_s3) + 0xC)) = 0x3F800000;
      temp_v1_3 = (unsigned char *) (D_00470570 + counters.offset);
      *((s8 *) (((s8 *) temp_s3) + 0x38)) = (s8) (*((s8 *) (((s8 *) temp_v1_3) + 0x14ED)));
      *((s16 *) (((s8 *) temp_s3) + 0x34)) = (s16) (*((s32 *) (((s8 *) temp_v1_3) + 0x13D4)));
      *((s16 *) (new_var3 + 0x36)) = (s16) (*((s32 *) (((s8 *) temp_v1_3) + 0x252C)));
      FUN_00243600(var_s4);
      FUN_00241d60(var_s4);
      *((s32 *) (new_var3 + 0x40)) = create_ordered_resource_record_for_descriptor(temp_s6, 0x400008, 0);
      *((s32 *) (((s8 *) temp_s3) + 0x44)) = create_ordered_resource_record_for_descriptor(temp_s7, 0x400008, 0);
      *((s32 *) (((s8 *) temp_s3) + 0x48)) = create_ordered_resource_record_for_descriptor(temp_fp, 0x400008, 0);
      var_s4 += 1;
      var_s1 += 0x1A4;
      counters.resource += 0x600;
      spA0 += 0x80;
      new_var = D_0046FE44;
      counters.offset += 0x2020;
    }
    while (var_s4 < (*((s16 *) (((s8 *) D_0046FE44) + 0x102))));
  }
  *((s16 *) (((s8 *) D_0046FE48) + 0x3D0)) = 1;
}








