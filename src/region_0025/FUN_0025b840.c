#include "m2c_prelude.h"

M2C_UNK FUN_0020d9f0();
void * FUN_00215320();
M2C_UNK memcpy_00125740();
extern void FUN_00212560();
extern void FUN_00210c20();
extern void FUN_00211650();

void FUN_0025b840(void *arg0)
{
  s32 new_var2;
  void *new_var;
  s8 *new_var3;
  s64 temp_s0;
  void *temp_v0;
  volatile unsigned long new_var4;
  void *temp_v0_2;
  int new_var5;
  temp_s0 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x1350));
  FUN_0020d9f0(*((s32 *) (((s8 *) arg0) + 0)));
  temp_v0 = FUN_00215320((s16) temp_s0, 0x80);
  new_var3 = (s8 *) arg0;
  if (temp_v0 != ((void *) 0))
  {
    *((void **) (((s8 *) temp_v0) + 8)) = (void *) (&FUN_00211650);
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
    *((f32 *) (((s8 *) temp_v0) + 0x18)) = (f32) (*((f32 *) (new_var3 + 0x20)));
    temp_s0 = (s64) (((s64) temp_s0) << 0x30);
    temp_v0_2 = FUN_00215320(temp_s0 >> 0x30, 0x100);
    if (temp_v0_2 != ((void *) 0))
    {
      new_var = (void *) (&FUN_00212560);
      *((void **) (((s8 *) temp_v0_2) + 8)) = (void *) (&FUN_00210c20);
      *((void **) (((s8 *) temp_v0_2) + 0xC)) = new_var;
      *((f32 *) (((s8 *) temp_v0_2) + 0x18)) = *((f32 *) (((s8 *) arg0) + 0x20));
      memcpy_00125740(((u8 *) temp_v0_2) + 0x20, arg0, new_var5 = 0x58);
    }
  }
}



