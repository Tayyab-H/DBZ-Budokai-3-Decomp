#include "m2c_prelude.h"

void FUN_001d39d0(void *);
void FUN_001d3b60(void *);
f32 get_render_scalar_value(void);
s32 is_render_feature_bit_0_set(void);
extern s32 D_00470590;

void FUN_001d3d10(void *arg0, s32 arg1)
{
  u8 *node;
  void **table;
  u8 *new_var;
  u8 *dst40;
  u8 *dst;
  u8 *src;
  if ((!arg0) || (!(*((void **) arg0))))
  {
    return;
  }
  {
    D_00470590 = arg1;
    if (is_render_feature_bit_0_set() || (get_render_scalar_value() <= 0.0f))
    {
      node = *((u8 **) (((u8 *) arg0) + 4));
      table = *((void ***) arg0);
      do
      {
        src = node + 0xC0;
        new_var = *((u8 **) (((((s32) (*((s16 *) ((*((u8 **) (node + 0x128))) + 0x48)))) << 2) + ((u32) table)) + 8));
        dst = new_var;
        dst40 = dst + 0x40;
        /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst40)
lqc2 vf1, 0(node)
lqc2 vf2, 0x10(node)
lqc2 vf3, 0x20(node)
lqc2 vf4, 0x30(node)
sqc2 vf1, 0(dst)
sqc2 vf2, 0x10(dst)
sqc2 vf3, 0x20(dst)
sqc2 vf4, 0x30(dst)
}
        node = *((u8 **) (node + 0x124));
      }
      while (node);
    }
    else
    {
      if ((*((s32 *) ((*((u8 **) (((u8 *) arg0) + 0xC))) + 0x18))) & 0x10)
      {
        FUN_001d39d0(arg0);
      }
      else
      {
        FUN_001d3b60(arg0);
      }
    }
  }
}

