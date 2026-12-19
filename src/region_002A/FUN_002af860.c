#include "m2c_prelude.h"

void FUN_002af650(void *arg0, void *arg1);

void FUN_002af860(void *arg0, void *arg1)
{
  *(f32 *)((s8 *)arg0 + 0x30) = *(f32 *)((s8 *)(*(void **)((s8 *)arg1 + 0x2C)) + 4);
  *(void **)((s8 *)arg0 + 0x10) = (void *)FUN_002af650;
  FUN_002af650(arg0, arg1);
}
