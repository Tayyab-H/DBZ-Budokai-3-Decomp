#include "m2c_prelude.h"

M2C_UNK append_descriptor_record_to_owner();
s32 create_nested_resource_descriptor_record(s32 a, u8 *b);
M2C_UNK memset_001258f8();
extern M2C_UNK D_0044B860[];
extern s32 D_00470660;
extern s32 D_00470668;
extern u8 *D_00526040[];
extern int *D_00526440[];

u8 *process_ordered_resource_descriptor_kind_0x20000(u8 *arg0)
{
  M2C_UNK *temp_a2;
  u8 *temp_a1;
  u8 *temp_a3;
  s8 *new_var;
  u8 *temp_s0;
  u8 *var_a1;
  temp_s0 = D_00526040[D_00470660];
  D_00470660 += 1;
  if (D_00470660 >= 0x100)
  {
    D_00470660 = 0;
  }
  memset_001258f8(temp_s0, 0, 0x50);
  *((s32 *) (((s8 *) temp_s0) + 0x10)) = (s32) (*((s32 *) (((s8 *) arg0) + 0)));
  temp_a3 = *((u8 **) (((s8 *) arg0) + 8));
  new_var = (s8 *) arg0;
  *((u8 **) (((s8 *) temp_s0) + 0x14)) = temp_a3;
  *((s32 *) (((s8 *) temp_s0) + 8)) = 0x4000;
  *((u8 **) (((s8 *) temp_s0) + 0x28)) = (u8 *) (temp_s0 + 0x30);
  *((u8 **) (((s8 *) temp_s0) + 0x34)) = (u8 *) (temp_s0 + 0x28);
  *((u8 **) (((s8 *) temp_s0) + 0x3C)) = (u8 *) (temp_s0 + 0x44);
  *((u8 **) (((s8 *) temp_s0) + 0x48)) = (u8 *) (temp_s0 + 0x3C);
  var_a1 = *((u8 **) (((s8 *) (*((u8 **) (((s8 *) arg0) + 8)))) + 0x24));
  if (var_a1 != ((void *) 0))
  {
    loop_4:
    if (((*((s32 *) (((s8 *) var_a1) + 4))) & 0xFFFF0000) == 0x20000)
    {
      *((s32 *) (((s8 *) temp_s0) + 0x1C)) = create_nested_resource_descriptor_record(*((s32 *) (((s8 *) arg0) + 0)), var_a1);
    }
    else
    {
      var_a1 = *((u8 **) (((s8 *) var_a1) + 0x28));
      if (var_a1 == ((void *) 0))
      {
      }
      else
      {
        goto loop_4;
      }
    }

  }
  append_descriptor_record_to_owner(*((s32 *) (((s8 *) arg0) + 0)), temp_s0);
  *((u8 **) (new_var + 4)) = temp_s0;
  temp_a2 = D_00526440[D_00470668];
  D_00470668 += 1;
  if (D_00470668 >= 0x800)
  {
    D_00470668 = 0;
  }
  temp_a1 = *((u8 **) (new_var + 4));
  *((M2C_UNK **) (((s8 *) temp_a2) + 4)) = (M2C_UNK *) (*((M2C_UNK **) (((s8 *) temp_a1) + 0x48)));
  *((M2C_UNK **) (((s8 *) temp_a2) + 0)) = (int *) (*(*((M2C_UNK **) (((s8 *) temp_a1) + 0x48))));
  *(*((M2C_UNK **) (((s8 *) temp_a1) + 0x48))) = (int) temp_a2;
  *((M2C_UNK **) (((s8 *) temp_a1) + 0x48)) = temp_a2;
  *((s32 *) (((s8 *) temp_a1) + 0x4C)) = (s32) ((*((s32 *) (((s8 *) temp_a1) + 0x4C))) + 1);
  *((M2C_UNK **) (new_var + 0xC)) = temp_a2;
  ((M2C_UNK (*)()) (*((s32 *) ((&(*(var_a1 = D_0044B860))) + ((*((u16 *) (((s8 *) (*((u8 **) (new_var + 8)))) + 4))) * 0x10)))))(arg0, temp_a1, temp_a2);
  return temp_s0;
}



