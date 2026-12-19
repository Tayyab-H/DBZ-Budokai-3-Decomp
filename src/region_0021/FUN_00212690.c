#include "m2c_prelude.h"

void * FUN_00215320();
M2C_UNK memset_001258f8();
extern void FUN_00211d80();

void FUN_00212690(void *arg0)
{
  u8 *temp_s0;
  u8 *temp_v0;
  int new_var;
  temp_v0 = FUN_00215320(*((s16 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x6C)))) + 0x1350)), *((s16 *) (((s8 *) arg0) + 0x50)));
  if (temp_v0 != ((void *) 0))
  {
    temp_s0 = temp_v0 + 0x20;
    *((void (**)()) (((s8 *) temp_v0) + 8)) = &FUN_00211d80;
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
    *((f32 *) (((s8 *) temp_v0) + 0x18)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x84)));
    memset_001258f8(temp_s0, 0, 0x50);
    *((s16 *) (((s8 *) temp_s0) + 0x48)) = (s16) (*((s16 *) (((s8 *) arg0) + 0x5A)));
    *((s16 *) (((s8 *) temp_s0) + 0x4A)) = (s16) (*((s16 *) (((s8 *) arg0) + 0x5C)));
    *((s32 *) (((s8 *) temp_s0) + 0x34)) = (s32) (*((s32 *) (((s8 *) arg0) + 0x70)));
    *((s16 *) (((s8 *) temp_s0) + 0x44)) = (new_var = (s16) (*((s32 *) (((s8 *) arg0) + 0x68))));
    *((s32 *) (((s8 *) temp_s0) + 0x40)) = (s32) (*((s32 *) (((s8 *) arg0) + 0x64)));
  }
}

