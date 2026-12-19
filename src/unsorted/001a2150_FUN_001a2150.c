#include "m2c_prelude.h"

s32 FUN_0011aa10(s32, s32, const char *, s32, s32, void *);
extern s32 D_004704E8;
extern s32 D_004704EC;
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern void (*D_0047055C)();
extern void FUN_001a2a10();

s32 FUN_001a2150(s32 arg0, s32 arg1, const char *path, void *buffer, s32 count)
{
  s32 result = FUN_0011aa10(arg0, arg1, path, 0, count, buffer);
  if (result == 0)
  {
    D_004704E8 = arg0;
    D_004704EC = arg1;
    D_004704F0 = 0xD;
    D_004704F4 = 0xD;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = FUN_001a2a10;
  }
  return result;
}
