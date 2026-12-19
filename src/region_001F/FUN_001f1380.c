#include "m2c_prelude.h"

void apply_render_parameter_pair_if_second_nonzero(u8 *, f32, f32);
M2C_UNK release_pool_block();
extern s32 D_0047062C;
extern s32 D_0051C770[];
extern f32 D_0051CD24[];

void FUN_001f1380(u8 *arg0)
{
  s32 i;
  unsigned int new_var;
  u8 *s1;
  f32 v;
  u8 *n;
  s1 = arg0 + 0x30;
  v = D_0051CD24[0];
  if (v < 0.0f)
  {
    return;
  }
  *((f32 *) (s1 + 0x38)) += v;
  v = *((f32 *) (s1 + 0x38));
  if (v < (*((f32 *) (s1 + 0x34))))
  {
    return;
  }
  if (v > ((f32) (*((s32 *) (s1 + 0x30)))))
  {
    release_pool_block(*((u8 **) (s1 + 0x14)));
    release_pool_block(*((u8 **) (s1 + 0xC)));
    i = 0;
    do
    {
      new_var = D_0051C770[i];
      if (new_var == ((s32) arg0))
      {
        *((u8 **) ((*((u8 **) (arg0 + 0x28))) + 0x24)) = *((u8 **) (arg0 + 0x24));
        *((u8 **) ((*((u8 **) (arg0 + 0x24))) + 0x28)) = *((u8 **) (arg0 + 0x28));
        D_0051C770[i] = 0;
        D_0047062C--;
        break;
      }
      i++;
    }
    while (i < 0x100);
    return;
  }
  *((f32 *) ((*((u8 **) (s1 + 0x14))) + 0x424)) = v;
  apply_render_parameter_pair_if_second_nonzero(*((u8 **) (s1 + 0x14)), 0.0f, 1.0f);
  return;
}

void __dummy(void);

