#include "m2c_prelude.h"

u8 * FUN_0021c3e0();
u8 * FUN_00254260();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern s32 D_0044FC20[];
typedef struct { u8 pad[0xEC0]; u8 *value; } Slot;
extern Slot *D_0046FDFC;
extern u8 *D_00470570;
extern s32 D_0058BF50[];
extern M2C_UNK D_0058BF70[];

s32 FUN_002408c0(void)
{
  s32 *var_a1;
  s32 *new_var[2];
  s32 temp_a0;
  s32 temp_v0_3;
  s32 temp_v1_2;
  Slot *var_s5;
  s32 var_s4;
  s32 var_s6;
  u8 *temp_v0;
  s32 var_s3;
  s32 var_s2;
  u8 *temp_v0_2;
  s32 var_s1;
  var_s5 = D_0046FDFC;
  var_s6 = 0;
  memset_001258f8(&(*D_0058BF70), 0, 0x640);
  var_s4 = 0;
  if (var_s4 < *((s32 *)((s8 *)D_00470570 + 0x88D8)))
  {
    new_var[1] = &(*D_0058BF50);
    do
    {
      var_s2 = -1;
      var_s3 = 0;
      var_s1 = -1;
      temp_v0 = FUN_0021c3e0(var_s4);
      if ((*D_0044FC20) != (-1))
      {
        var_a1 = &(*D_0044FC20);
        loop_4:
        if ((*((s16 *) (((s8 *) temp_v0) + 0x10))) == (*var_a1))
        {
          new_var[0] = (&(*(temp_v0 = D_0044FC20))) + (var_s3 * 0x10);
          temp_a0 = *((s32 *) (((s8 *) new_var[0]) + 8));
          if (temp_a0 != (-1))
          {
            var_s2 = ((*((s32 *) (((s8 *) new_var[0]) + 4))) << 0x10) | temp_a0;
          }
          temp_v1_2 = *((s32 *) (((s8 *) new_var[0]) + 0xC));
          if (temp_v1_2 != (-1))
          {
            var_s1 = temp_v1_2;
          }
        }
        else
        {
          var_a1 += 0x4;
          var_s3 += 1;
          if ((*var_a1) != (-1))
          {
            goto loop_4;
          }
        }

      }
      if (var_s1 == (-1))
      {
        var_s5->value = FUN_00254260(0);
      }
      else
      {
        var_s5->value = FUN_00254260(var_s1);
      }
      temp_v0_2 = var_s5->value;
      if (temp_v0_2 != ((void *) 0))
      {
        var_s6 = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_v0_2) + 8)))) + 0x10));
      }
      if (var_s2 != (-1))
      {
        *new_var[1] = queue_file_read_by_id(var_s2, 0, 1);
      }
      temp_v0_3 = *new_var[1];
      if (temp_v0_3 != 0)
      {
        var_s6 = temp_v0_3;
      }
      var_s4 += 1;
      var_s5 = (Slot *)((u8 *)var_s5 + 4);
      new_var[1] += 1;
    }
    while (var_s4 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))));
  }
  return var_s6;
}



