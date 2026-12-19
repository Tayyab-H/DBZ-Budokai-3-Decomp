#include "m2c_prelude.h"

typedef struct {
  u8 pad[0xF0];
} Entry0F0;

extern Entry0F0 D_005687D0[];

void *FUN_0020a720(s32 arg0)
{
  return &D_005687D0[arg0];
}

