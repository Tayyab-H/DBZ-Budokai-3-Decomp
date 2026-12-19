#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of update_atr_effect_kind_3 (.L002C6B38). */

M2C_UNK memset_001258f8();
extern s32 D_00470130;
extern s8 D_004703F4;
extern u8 *D_00470570;

s32 update_atr_effect_kind_3(u8 *arg0)
{
  u8 *new_var5;
  s64 new_var10;
  s8 *new_var8;
  unsigned char *new_var9;
  s8 *new_var6;
  f32 temp_f1;
  f32 var_f1;
  f32 var_f2;
  s32 new_var4;
  s32 temp_a0;
  s8 *new_var7;
  u8 *temp_s0;
  s8 *new_var3;
  s8 *new_var2;
  u8 *temp_s1;
  u8 *temp_s2;
  s8 *new_var;
  u8 *temp_s3;
  u8 *temp_v0;
  u8 *temp_v1;
  new_var4 = *((s16 *) (((s8 *) arg0) + 0x3E));
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0));
  temp_a0 = D_00470130 + (new_var4 * 0xF80);
  temp_s3 = (unsigned char *) (temp_a0 + ((*((s16 *) (((s8 *) arg0) + 0x5C))) << 6));
  new_var8 = (s8 *) temp_s3;
  new_var9 = (unsigned char *) (temp_a0 + 0xF40);
  temp_s2 = new_var9;
  new_var2 = (s8 *) arg0;
  temp_s1 = (unsigned char *) (temp_a0 + 0xF00);
  new_var7 = (s8 *) temp_s2;
  if ((*((s16 *) (((s8 *) arg0) + 0x38))) & 0x8000)
  {
    return 1;
  }
  new_var3 = new_var8;
  ;
  new_var6 = (s8 *) temp_s1;
  new_var6 = new_var6 + 0x34;
  if ((*((u8 **) (new_var3 + 0x34))) != ((void *) 0))
  {
    temp_v0 = *((u8 **) new_var6);
    if (temp_s3 == temp_v0)
    {
      *((u8 **) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) new_var6))) + 0x34)))) + 0x38)) = temp_s1;
      new_var = ((s8 *) (*((u8 **) new_var6))) + 0x34;
      new_var5 = (*((u8 **) new_var6) = (u8 *) (*((u8 **) new_var)));
    }
  }
  memset_001258f8(temp_s3, 0, 0x40);
  *((u8 **) (new_var3 + 0x34)) = temp_s2;
  *((u8 **) (new_var3 + 0x38)) = (u8 *) (*((u8 **) (new_var7 + 0x38)));
  *((u8 **) (((s8 *) temp_s2) + 0x38)) = temp_s3;
  *((u8 **) (((s8 *) (*((u8 **) (new_var3 + 0x38)))) + 0x34)) = temp_s3;
  {
    u8 *vu_ptr0 = (u8 *) (*((s32 *) (((s8 *) arg0) + 0xC)));
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(temp_s3)
}
  }
  temp_v1 = *((u8 **) (new_var3 + 0x38));
  {
    u8 *vu_ptr0 = (u8 *) (temp_s3 + 0x20);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_s3)
lqc2 vf2, 0(temp_v1)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr0)
}
  }
  if (D_00470570 != ((void *) 0))
  {
    var_f1 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
  }
  else
  {
    if (D_004703F4 != 3)
    {
      var_f1 = 1.0f;
    }
    else
    {
      var_f1 = 1.2f;
      new_var3++;
      new_var3--;
      new_var3 = new_var8;
    }
  }
  new_var4 = *((s32 *) (((s8 *) temp_s0) + 0x5C));
  *((f32 *) (new_var3 + 0x30)) = (f32) (((f32) new_var4) * var_f1);
  *((s32 *) (new_var3 + 0x3C)) = (s32) (*((s16 *) (((s8 *) arg0) + 0x5C)));
  *((s16 *) (((s8 *) arg0) + 0x5C)) = (s16) ((new_var4 = *((s16 *) (((s8 *) arg0) + 0x5C))) + 1);
  *((s32 *) (((s8 *) arg0) + 0x40)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x40))) + 1);
  new_var4 = *((s32 *) (((s8 *) temp_s0) + 0x5C));
  new_var = (s8 *) arg0;
  if ((*((s32 *) (((s8 *) arg0) + 0x40))) >= new_var4)
  {
    *((s32 *) (new_var + 0x40)) = new_var4;
    new_var7 = ((s8 *) (*((u8 **) new_var6))) + 0x3C;
    *((s16 *) (new_var + 0x5C)) = (s16) (*((s32 *) new_var7));
  }
  if (D_00470570 != ((void *) 0))
  {
    var_f2 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
  }
  else
  {
    if (D_004703F4 != 3)
    {
      var_f2 = 1.0f;
    }
    else
    {
      var_f2 = 1.2f;
    }
  }
  temp_f1 = (*((f32 *) (new_var2 + 0x20))) - var_f2;
  *((f32 *) (new_var + 0x20)) = temp_f1;
  if (temp_f1 < 0.0f)
  {
    *((f32 *) (((s8 *) arg0) + 0x20)) = 0.0f;
    *((s16 *) (new_var + 0x38)) = (s16) ((*((s16 *) (new_var + 0x38))) | (~0x7FFF));
  }
  return 0;
}
