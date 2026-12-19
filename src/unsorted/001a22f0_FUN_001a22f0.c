#include "m2c_prelude.h"
#include <stdint.h>

extern s32 FUN_0011ae00(s32, s32, const char *);
extern s32 D_004704E8;
extern s32 D_004704EC;
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern void (*D_0047055C)(s32, s32);
extern void FUN_001a2b10(s32, s32);

s32 FUN_001a22f0(s32 arg0, s32 arg1, s32 pathname_word)
{
  const char *pathname = (const char *)(uintptr_t)(u32)pathname_word;
  s32 status = FUN_0011ae00(arg0, arg1, pathname);
  if (status == 0)
  {
    D_004704E8 = arg0;
    D_004704EC = arg1;
    D_004704F0 = 0xF;
    D_004704F4 = 0xF;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = FUN_001a2b10;
  }
  return status;
}