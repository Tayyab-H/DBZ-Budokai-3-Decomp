#include "m2c_prelude.h"

s32 * FUN_0021c620();
s32 FUN_0021c660();
M2C_UNK FUN_002cc840();
M2C_UNK FUN_002ccb70();
s32 find_character_animation_scale_key_index();
M2C_UNK retire_tcb_record();
extern void *D_00470570;
extern f32 D_00470710;
extern s32 D_00470920;

void FUN_002cd1b0(void *arg0)
{
  s8 *new_var4;
  s32 new_var5[2];
  unsigned int new_var;
  unsigned int new_var6[2];
  s32 var_v1;
  s8 *new_var2;
  void *temp_s3;
  if (D_00470570 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  if (var_v1 == 0)
  {
    temp_s3 = ((u8 *) arg0) + 0x30;
    new_var4 = (s8 *) temp_s3;
    new_var6[0] = (*((s32 *) (((s8 *) arg0) + 0x30))) + 0x30;
    new_var = 8;
    new_var5[0] = FUN_0021c660(*((s32 *) (((s8 *) arg0) + 0x3C)));
    new_var5[1] = find_character_animation_scale_key_index(*((s32 *) (new_var4 + 0xC)));
    new_var2 = new_var4;
    *((f32 *) (new_var2 + 8)) = (f32) ((*((f32 *) (new_var2 + 8))) + D_00470710);
    if ((*FUN_0021c620(*((s32 *) (new_var2 + 0xC)))) & 0x80)
    {
      if (D_00470920 == 0)
      {
        FUN_002ccb70(new_var6[0], new_var5[0], new_var5[1], 1);
        D_00470920 = 1;
      }
    }
    else
    {
      D_00470920 = 1;
      D_00470920 = 0;
    }
    new_var6[1] = new_var5[0];
    new_var6[1] = new_var5[0];
    FUN_002cc840(new_var6[0], new_var6[1], 1);
    if (!((*((f32 *) (new_var2 + new_var))) < 30.0f))
    {
      retire_tcb_record(arg0);
    }
  }
}





