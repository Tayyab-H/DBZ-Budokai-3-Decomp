#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
u8 * register_priority_ordered_record();
extern M2C_UNK D_0044AE80[];
extern M2C_UNK D_004698C8[];
extern s32 D_0051CCE0[];
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
extern void FUN_001f32f0();
extern void FUN_001f3740();
extern void FUN_001f34e0();
extern void FUN_001f38f0();

void register_static_callback_record_for_index(s32 arg0)
{
  M2C_UNK saved_reg_s2;
  unsigned char *new_var2;
  s32 *temp_s3;
  s32 *var_s0;
  s8 *new_var3;
  M2C_UNK new_var[2];
  s32 var_a3;
  s8 *var_a2;
  u8 *temp_s4;
  u8 *temp_s6;
  u8 *temp_v1;
  u8 *var_s2;
  var_s0 = ((s8 *) ((*D_0051CD14) + ((*D_0051CD20) * 0x24))) + 0xC;
  new_var[1] = (*((s32 *) var_s0)) + (arg0 << 5);
  temp_s3 = *(s32 **)((s8 *)D_0044AE80 + ((*D_0051CCE0) * 0x5C) + ((*D_0051CD20) << 5));
  new_var2 = (unsigned char *) new_var[1];
  temp_s4 = new_var2;
  if (temp_s3 != ((void *) 0))
  {
    new_var[0] = 0;
    if ((*temp_s3) >= 0)
    {
      do
      {
        var_s0 = (new_var3 = temp_s3) + (new_var[0] * 0x10);
        if (arg0 == (*var_s0))
        {
          var_s2 = register_priority_ordered_record(0x81000000, &(*D_004698C8), temp_s4, &FUN_001f32f0, &FUN_001f34e0);
          new_var3 = ((s8 *) var_s2) + 0x30;
          temp_s6 = var_s2 + 0x30;
          memset_001258f8(temp_s6, 0, 0x80);
          *((s32 **) temp_s6) = var_s0;
          memset_001258f8(temp_s6 + 0x10, 0, 0x10);
          memset_001258f8(temp_s6 + 0x20, 0, 0x10);
          if (arg0 == (*var_s0))
          {
            do
            {
              var_s0 = (s32 *) ((u8 *) var_s0 + 0x10);
              new_var[0] += 1;
            }
            while (arg0 == (*var_s0));
          }
        }
        else
        {
          new_var[0] += 1;
        }
      }
      while ((*(s32 *)((s8 *)temp_s3 + (new_var[0] * 0x10))) >= 0);
    }
  }
  else
  {
    var_s2 = register_priority_ordered_record(0x81000000, &(*D_004698C8), temp_s4, &FUN_001f3740, &FUN_001f38f0);
    memset_001258f8(var_s2 + 0x30, 0, 0x80);
  }
  *((s32 *) (((s8 *) var_s2) + 0x20)) = (*((s32 *) (((s8 *) var_s2) + 0x20))) & (~0x20);
  *((s32 *) (((s8 *) var_s2) + 0x20)) = (s32) ((*((s32 *) (((s8 *) var_s2) + 0x20))) | 0x20);
  temp_v1 = *(*((u8 ***) (((s8 *) (*(*((u8 ***) (((s8 *) temp_s4) + 4))))) + 0x1C)));
  saved_reg_s2 = 0;
  if (temp_v1 != ((void *) 0))
  {
    new_var[1] = *((u32 *) (((s8 *) temp_v1) + 0x10));
    var_a3 = 0;
    if (0 < new_var[1])
    {
      var_a2 = *((s8 **) (((s8 *) temp_v1) + 0x1C));
      do
      {
        if ((*var_a2) == 0x58)
        {
          saved_reg_s2 |= 0x200;
        }
        var_a3 += 1;
        var_a2 += 0x20;
      }
      while (var_a3 < new_var[1]);
    }
  }
  *((s32 *) (((s8 *) var_s2) + 0x20)) = (s32) ((*((s32 *) (((s8 *) var_s2) + 0x20))) & (~saved_reg_s2));
  *((s32 *) (((s8 *) var_s2) + 0x20)) = (s32) ((*((s32 *) (((s8 *) var_s2) + 0x20))) | saved_reg_s2);
}
