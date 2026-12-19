#include "m2c_prelude.h"

void dispatch_transform_channel_sample(s32 a0, void *a1, s32 a2, f32 f12);

void character_light_init_mode_5(void *arg0, void *arg1)
{
  s8 *new_var7;
  s8 *new_var3;
  s8 *new_var5;
  s8 *new_var4;
  volatile unsigned short new_var;
  s8 *new_var2;
  long long new_var6;
  new_var2 = (s8 *) arg0;
  *((s32 *) (new_var2 + 4)) = 5;
  *((void **) (((s8 *) arg0) + 0x20)) = (void *) (*((void **) (((s8 *) arg1) + 0x10)));
  *((s32 *) (((s8 *) arg0) + 0x24)) = (s32) (*((s16 *) (((s8 *) arg1) + 0x14)));
  *((f32 *) (new_var2 + 0x28)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x18)));
  *((f32 *) (((s8 *) arg0) + 0x34)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x1C)));
  *((s32 *) (new_var2 + 0x30)) = 0;
  new_var3 = (s8 *) arg1;
  *((s32 *) (new_var2 + 0x2C)) = (s32) (*((s32 *) (((s8 *) (((*((s32 *) (new_var2 + 0x24))) * (0x10 & 0xFFFFu)) + (*((s32 *) ((new_var5 = (s8 *) (*((void **) (new_var2 + 0x20)))) + 0x14))))) + 8)));
  if (((*((s16 *) (new_var3 + 0x16))) & 2) && (!((*((s32 *) (new_var2 + 0x30))) & 2)))
  {
    ;
    new_var7 = (s8 *) arg0;
    new_var4 = new_var7;
    new_var2 = new_var4;
    new_var6 = *((s32 *) (new_var2 + 0));
    dispatch_transform_channel_sample(new_var6, *((void **) (new_var2 + 0x20)), *((s32 *) (new_var4 + 0x24)), *((f32 *) (new_var4 + 0x28)));
  }
  *((s32 *) (new_var2 + 0x30)) = (s32) (*((s16 *) (new_var3 + 0x16)));
}






