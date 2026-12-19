#include "m2c_prelude.h"

u8 * register_priority_ordered_record();
extern M2C_UNK D_004698D0[];
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
extern void FUN_001f3a60();
extern void FUN_001f3c10();

void register_ground_callback_record_for_index(s32 arg0)
{
  int new_var;
  s32 temp_a1;
  s8 *new_var3;
  s32 var_a3;
  s8 *var_a2_2;
  int new_var4;
  u8 *temp_a0;
  u8 *temp_s0;
  u8 *temp_v0;
  u8 *temp_v1;
  s8 *new_var2;
  u8 *var_v1;
  temp_a1 = (temp_a1 = 0);
  new_var4 = (*D_0051CD14) + ((*D_0051CD20) * 0x24);
  temp_s0 = (unsigned char *) ((*((s32 *) (((s8 *) new_var4) + 0xC))) + (arg0 << 5));
  new_var3 = (s8 *) temp_s0;
  temp_a0 = *((u8 **) (new_var3 + 4));
  ;
  new_var2 = (s8 *) temp_a0;
  if (0 < (*((s32 *) (((s8 *) temp_a0) + 4))))
  {
    var_v1 = temp_a0;
    do
    {
      *((s32 *) (((s8 *) var_v1) + 8)) = 0;
      temp_a1 += 1;
      var_v1 += 8;
    }
    while (temp_a1 < (*((s32 *) (new_var2 + 4))));
  }
  temp_v0 = register_priority_ordered_record(0x80000000, &(*D_004698D0), temp_s0, &FUN_001f3a60, &FUN_001f3c10);
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) & (~0x10));
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) | 0x10);
  temp_v1 = *(*((u8 ***) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (new_var3 + 4)))) + 0)))) + 0x1C)));
  new_var = 0;
  if (temp_v1 != ((void *) 0))
  {
    temp_a1 = *((s32 *) (((s8 *) temp_v1) + 0x10));
    var_a3 = 0;
    if (0 < temp_a1)
    {
      var_a2_2 = *((s8 **) (((s8 *) temp_v1) + 0x1C));
      do
      {
        if ((*var_a2_2) == 0x58)
        {
          new_var |= 0x200;
        }
        var_a3 += 1;
        var_a2_2 += 0x20;
      }
      while (var_a3 < temp_a1);
    }
  }
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) & (~new_var));
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) | new_var);
}





