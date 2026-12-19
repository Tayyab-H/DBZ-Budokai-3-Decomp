#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a0ad0(s32 arg0, s32 arg1, void *arg2)
{
  void *temp_v1;
  s32 *tbl = *((s32 **) (((u8 *) D_004708CC) + 0x44));
  temp_v1 = (void *) (tbl[arg0] + ((arg1 * 4) * 56));
  *((f32 *) (((s8 *) temp_v1) + 4)) = (f32) (*((f32 *) (((s8 *) arg2) + 0)));
  *((f32 *) (((s8 *) temp_v1) + 0xC)) = (f32) (*((f32 *) (((s8 *) arg2) + 4)));
  *((f32 *) (((s8 *) temp_v1) + 8)) = (f32) (*((f32 *) (((s8 *) arg2) + 8)));
  *((s32 *) (((s8 *) temp_v1) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v1) + 0x14)) = 0;
}

