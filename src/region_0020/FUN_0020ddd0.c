#include "m2c_prelude.h"

extern u8 *D_0046FDCC;
extern M2C_UNK D_00568C90[];

void FUN_0020ddd0(s32 arg0, u8 *arg1)
{
  f32 *new_var;
  u8 *temp_v1;
  new_var = (f32 *) (((s8 *) D_0046FDCC) + 0x64);
  temp_v1 = ((u8 *) D_00568C90) +(arg0 * 0x2140);
  *((f32 *) (((s8 *) D_0046FDCC) + 0x60)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x2118)));
  if (((!D_0046FDCC) && (!D_0046FDCC)) && (!D_0046FDCC))
  {
  }
  *new_var = (f32) (*((f32 *) (((s8 *) arg1) + 0x211C)));
  *((f32 *) (((s8 *) temp_v1) + 0x2130)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x2130)));
  *((f32 *) (((s8 *) temp_v1) + 0x30)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x30)));
  *((f32 *) (((s8 *) temp_v1) + 0x34)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x34)));
  *((f32 *) (((s8 *) temp_v1) + 0x38)) = (f32) (*((f32 *) (((s8 *) arg1) + 0x38)));
}

