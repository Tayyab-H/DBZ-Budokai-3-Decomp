#include "m2c_prelude.h"

s32 FUN_0011a820(s32, s32, void *, void *, void *);
extern s32 D_004704E8, D_004704EC, D_004704F0, D_004704F4;
extern s32 D_004704F8, D_004704FC, D_00470500, D_00470504, D_00470508;
extern void (*D_0047055C)(void);
extern u8 D_00492E40[];
extern void FUN_001a26d0(void);

s32 FUN_001a2010(s32 arg0, s32 arg1, s32 arg2)
{
  u8 *entry = D_00492E40 + (u32)arg0 * 64u + (u32)arg1 * 16u;
  s32 result = FUN_0011a820(arg0, arg1, entry, entry + 8, entry + 4);
  if (result == 0)
  {
    D_004704E8 = arg0;
    D_004704EC = arg1;
    D_004704F0 = 1;
    D_004704F4 = 1;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_00470504 = 0;
    D_00470508 = 0;
    D_00470500 = arg2;
    D_0047055C = FUN_001a26d0;
  }
  return result;
}
