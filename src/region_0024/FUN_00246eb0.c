#include "m2c_prelude.h"

M2C_UNK FUN_00215040();
M2C_UNK memset_001258f8();
u8 * register_tcb(void *, s32, s32, s32, s32, u8 *);
M2C_UNK retire_tcb_record();
extern u8 *D_0046FE4C;
extern s8 D_004703F4;
extern u8 *D_00470570;
extern void FUN_00244660();
extern u8 D_0046ACF8[];

void FUN_00246eb0(u8 *arg0)
{
  f32 var_f1;
  f32 var_f1_2;
  s32 temp_a0;
  u8 *temp_s0;
  u8 *temp_v1;
  u8 *temp_v1_2;
  u8 *new_var2;
  u8 *temp_v0;
  u8 *new_var;
  s8 *new_var3;
  new_var2 = (u8 *) arg0;
  if ((*((s32 *) (((s8 *) arg0) + 0xB9C))) == 0x2A)
  {
    *((s16 *) (((s8 *) D_0046FE4C) + 0x91A)) = 0;
    temp_v0 = D_0046FE4C + ((*((s32 *) (new_var2 + 0x1350))) * 0x480);
    new_var = (u8 *) (temp_v0 + 0x10);
    temp_a0 = *((s32 *) (((s8 *) temp_v0) + 0x34));
    if (temp_a0 != 0)
    {
      retire_tcb_record(temp_a0);
      *((s32 *) (new_var + 0x24)) = 0;
    }
    FUN_00215040((s16) (*((s32 *) (new_var2 + 0x1350))), 0x800, 0xC6);
    temp_v1 = D_0046FE4C + ((*((s32 *) (new_var2 + 0x1350))) * 0x480);
    temp_s0 = temp_v1 + 0x10;
    temp_a0 = *((s32 *) (((s8 *) temp_v1) + 0x34));
    new_var3 = (s8 *) temp_s0;
    if (temp_a0 == 0)
    {
      *((u8 **) (new_var3 + 0x24)) = register_tcb(FUN_00244660, 0, 0x5900, 0x400, 0x800002, D_0046ACF8);
      temp_v1 = *((u8 **) (new_var3 + 0x24));
      if (temp_v1 != 0)
      {
        temp_s0 = temp_v1 + 0x30;
        memset_001258f8(temp_s0, 0, 0x18);
        *((s32 *) (temp_s0 + 0x10)) = 0;
        if (D_00470570 != 0)
        {
          var_f1 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
        }
        else
        {
          var_f1 = (D_004703F4 != 3) ? (1.0f) : (1.2f);
        }
        *((f32 *) (temp_s0 + 0x14)) = 800.0f * var_f1;
        if (D_00470570 != 0)
        {
          var_f1_2 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
        }
        else
        {
          var_f1_2 = (D_004703F4 != 3) ? (1.0f) : (1.2f);
        }
        *((f32 *) (temp_s0 + 0xC)) = 400.0f * var_f1_2;
        *((u8 **) temp_s0) = new_var2;
      }
    }
  }
}

