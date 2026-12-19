#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;


extern M2C_UNK D_0030DBB0[];

void FUN_0030dc00(tcb_record *record)
{
  u8 *arg0 = (u8 *)record;
  M2C_UNK *callback;
  s16 count;
  count = *((s16 *)(arg0 + 0x38)) = (*((s32 *) ((*((u8 **) (arg0 + 0x34))) + 0x10))) - 5;
  *((s16 *) (arg0 + 0x3A)) = 3;
  *((s16 *) (arg0 + 0x3C)) = 0;
  *((f32 *) (arg0 + 0x48)) = 300.0f;
  *((f32 *) (arg0 + 0x4C)) = 342.0f;
  *((f32 *) (arg0 + 0x40)) = 13260.0f / ((f32) count);
  *((s32 *) (arg0 + 0x44)) = 0;
  if (D_0030DBB0 == 0) callback = 0;
  else callback = D_0030DBB0;
  *((M2C_UNK **) (arg0 + 0x1C)) = callback;
}
