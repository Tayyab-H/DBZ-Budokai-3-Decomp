#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cbe80(void *arg0, u8 *arg1)
{
  u8 *p = *((u8 **) (arg1 + 0x2C));
  u8 *obj = *((u8 **) (((u8 *) (((*((s32 *) (p + 0xC))) << 2) + D_00470570)) + 0x8934));
  s16 idx = *((s16 *) ((*((u8 **) (obj + 0xB8C))) + ((*((s32 *) (p + 4))) * 2)));
  long new_var;
  new_var = idx * 2;
  *((new_var + (*(*((u32 ***) (obj + 0xB88))))) + 2) = *((s32 *) p);
  idx++;
  idx--;
  return 1;
}


