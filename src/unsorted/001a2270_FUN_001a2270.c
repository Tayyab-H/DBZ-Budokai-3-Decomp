#include "m2c_prelude.h"
#include <stdint.h>

extern s32 FUN_0011a1e8(s32, s32, const char *);
extern s32 D_004704E8;
extern s32 D_004704EC;
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern void (*D_0047055C)(s32, s32);
extern void FUN_001a2a90(s32, s32);

s32 FUN_001a2270(s32 arg0, s32 arg1, s32 pathname_word)
{
  const char *pathname = (const char *)(uintptr_t)(u32)pathname_word;
  s32 status = FUN_0011a1e8(arg0, arg1, pathname);
  if (status == 0)
  {
    D_004704E8 = arg0;
    D_004704EC = arg1;
    D_004704F0 = 0xB;
    D_004704F4 = 0xB;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = FUN_001a2a90;
  }
  return status;
}