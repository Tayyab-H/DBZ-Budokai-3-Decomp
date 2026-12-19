#include "m2c_prelude.h"

extern u8 D_00447440[];
extern u8 D_00447450[];
extern u8 *D_00470570;

void select_character_animation_variant(u8 *arg0, s32 arg1)
{
  s32 var_a1;
  u8 *temp_v1;
  u8 *var_t4;
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x568));
  *((s32 *) (((s8 *) arg0) + 0x554)) = arg1;
  *((s32 *) (((s8 *) arg0) + 0x558)) = arg1;
  if (arg1 < 0)
  {
    *((s32 *) (((s8 *) arg0) + 0x52C)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x66C)) = 1;
    return;
  }
  var_a1 = *((s32 *) (((s8 *) temp_v1) + 0x1CF8));
  if ((*((u16 *) (((s8 *) temp_v1) + 0x1DB4))) & (1 << arg1))
  {
    var_t4 = (temp_v1 + (arg1 * 0x14)) + 0x1D14;
  }
  else
  {
    var_t4 = (unsigned char *) ((var_a1 + (arg1 * 0x14)) + 0xD4);
  }
  *((u8 **) (((s8 *) arg0) + 0x560)) = var_t4;
  *((s32 *) (((s8 *) arg0) + 0x564)) = (s32) (*((s32 *) (((s8 *) var_t4) + 0x10)));
  *((s32 *) (((s8 *) arg0) + 0x54C)) = (s16) (*((s16 *) (((*((s16 *) (((s8 *) var_t4) + 4))) * 8) + (((u8 *) D_00447450) + ((*((s16 *) (((s8 *) var_t4) + 2))) * 0x60)))));
  *((s32 *) (((s8 *) arg0) + 0x550)) = (s32) (*((s8 *) (((s8 *) (arg1 + (u32) temp_v1)) + 0x1D0C)));
  *((s32 *) (((s8 *) arg0) + 0x55C)) = (s32) (*((s32 *) (((u8 *) D_00447440) + ((*((s16 *) (((s8 *) var_t4) + 2))) * 0x60))));
  if (arg1 != 0)
  {
    arg1 *= 0x1C;
    var_a1 = *((s32 *) (((s8 *) (arg1 + (u32) temp_v1)) + 0x1DFC));
  }
  else
  {
    var_a1 = 0;
  }
  *((s32 *) (((s8 *) arg0) + 0x2C0)) = var_a1;
  *((s32 *) (((s8 *) arg0) + 0x2C4)) = (s32) (*((s32 *) (((s8 *) temp_v1) + 0x1DFC)));
  *((s32 *) (((s8 *) arg0) + 0x2C8)) = (s32) (*((s32 *) (((s8 *) D_00470570) + 0x824)));
}

