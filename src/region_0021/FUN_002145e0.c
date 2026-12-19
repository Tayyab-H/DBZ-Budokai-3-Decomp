#include "m2c_prelude.h"

M2C_UNK FUN_00209950();
s32 FUN_0020ad30();
s32 FUN_0020ae80();
s32 FUN_0020b020();
u8 * FUN_00215320();
s32 create_ordered_resource_record_with_children();
M2C_UNK memset_001258f8();
extern void FUN_002122a0();
extern void FUN_00212650();

void FUN_002145e0(u8 *arg0)
{
  M2C_UNK var_a1;
  s16 temp_a2;
  M2C_UNK new_var4[2];
  s32 temp_s0_2;
  s32 temp_v0_2;
  s64 new_var3;
  s64 temp_a0;
  s8 *new_var2;
  u8 *temp_v0;
  u8 *temp_s1;
  s16 new_var5;
  s8 *new_var;
  temp_v0 = FUN_00215320(*((s16 *) (((s8 *) (*((u8 **) (arg0 + 0x6C)))) + 0x1350)), *((s16 *) (((s8 *) arg0) + 0x50)));
  if (temp_v0 != ((void *) 0))
  {
    *((M2C_UNK **) (((s8 *) temp_v0) + 8)) = &FUN_002122a0;
    *((M2C_UNK **) (((s8 *) temp_v0) + 0xC)) = &FUN_00212650;
    temp_s1 = temp_v0 + 0x20;
    new_var4[0] = (*((f32 *) (((s8 *) temp_v0) + 0x18)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x84))));
    memset_001258f8(temp_s1, 0, 0x50);
    new_var = (s8 *) arg0;
    new_var3 = *((s16 *) (new_var + 0x50));
    new_var4[0] = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x6C)))) + 0x1350));
    new_var2 = (s8 *) temp_v0;
    new_var5 = *((s16 *) (new_var + 0xA2));
    temp_v0_2 = FUN_0020b020(new_var4[0], *((s16 *) (new_var + 0x96)), new_var5);
    if (temp_v0_2 != 0)
    {
      temp_a0 = ((s64) (new_var3 << 0x30)) >> 0x30;
      switch (((s64) (new_var3 << 0x30)) >> 0x30)
      {
        case 0x1:
          if (new_var4[0] != 0)
        {
          var_a1 = 0x04000020;
        }
        else
        {
          var_a1 = 0x04000010;
        }
          break;

        case 0x2:
          if (new_var4[0] != 0)
        {
          var_a1 = 0x04000008;
        }
        else
        {
          var_a1 = 0x04000004;
        }
          break;

        case 0x4:
          if (new_var4[0] != 0)
        {
          var_a1 = 0x400020;
        }
        else
        {
          var_a1 = 0x400010;
        }
          break;

        case 0x8:
          var_a1 = 0x400008;
          break;

        case 0x10:
          var_a1 = 0x04000002;
          break;

        case 0x400:
          var_a1 = 0x04000040;
          break;

        case 0x800:
          if (new_var4[0] != 0)
        {
          var_a1 = 0x04000100;
        }
        else
        {
          var_a1 = 0x04000080;
        }
          break;

        default:
          var_a1 = 0;
          break;

      }

      *((s32 *) (new_var2 + 0x10)) = create_ordered_resource_record_with_children(temp_v0_2, var_a1, 0);
    }
    temp_s0_2 = *((s32 *) (((s8 *) (*((u8 **) (new_var + 0x6C)))) + 0x1350));
    *((s32 *) (((s8 *) temp_s1) + 0x20)) = FUN_0020b020(temp_s0_2, *((s16 *) (new_var + 0x94)), *((s16 *) (new_var + 0xA0)));
    *((s32 *) (((s8 *) temp_s1) + 0x28)) = FUN_0020ad30(temp_s0_2, *((s16 *) (new_var + 0x94)), *((s16 *) (new_var + 0xA0)));
    temp_a2 = *((s16 *) (new_var + 0xA4));
    if (temp_a2 > 0)
    {
      *((s32 *) (((s8 *) temp_s1) + 0x24)) = FUN_0020ae80(temp_s0_2, *((s16 *) (new_var + 0x98)), temp_a2);
    }
    else
    {
      *((s32 *) (((s8 *) temp_s1) + 0x24)) = 0;
    }
    if ((*((u32 *) (temp_v0 + 0x10))) != 0)
    {
      /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(temp_s1)
}
      if ((*((s32 *) (new_var + 0x74))) & 0x10)
      {
        FUN_00209950(*((s32 *) (((s8 *) temp_v0) + 0x10)), arg0 + 0x40, 0);
      }
      *((s32 *) (((s8 *) temp_s1) + 0x3C)) = (s32) (*((s32 *) (new_var + 0x78)));
      *((s16 *) (((s8 *) temp_s1) + 0x48)) = (s16) (*((s16 *) (new_var + 0x5A)));
      *((s16 *) (((s8 *) temp_s1) + 0x4A)) = (s16) (*((s16 *) (new_var + 0x5C)));
      *((s32 *) (((s8 *) temp_s1) + 0x34)) = (s32) (*((s32 *) (new_var + 0x70)));
      *((s16 *) (((s8 *) temp_s1) + 0x44)) = (s16) (*((s32 *) (new_var + 0x68)));
      *((s32 *) (((s8 *) temp_s1) + 0x2C)) = (s32) (*((s32 *) (new_var + 0x74)));
    }
  }
}




