#include "m2c_prelude.h"

M2C_UNK FUN_002a24b0();
s32 queue_file_read_by_id();
extern s32 D_005AB8A0[];
extern s32 D_005AB8A4[];
extern s32 D_005AB8A8[];
extern s32 D_005AB8AC[];
extern s32 D_005AB8B0[];

void FUN_002a2670(u8 *arg0, s32 arg1)
{
  *D_005AB8A0 = queue_file_read_by_id(0x609, 0, 1);
  *D_005AB8A4 = queue_file_read_by_id(0x60A, 0, 1);
  *D_005AB8A8 = queue_file_read_by_id(0x608, 0, 1);
  *D_005AB8AC = queue_file_read_by_id(0x606, 0, 1);
  *D_005AB8B0 = queue_file_read_by_id(0x607, 0, 1);
  *((M2C_UNK (**)(u8 *, s32)) (((s8 *) arg0) + 0x10)) = FUN_002a24b0;
  FUN_002a24b0(arg0, arg1);
}


