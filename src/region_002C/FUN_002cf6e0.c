#include "m2c_prelude.h"

void FUN_00144430(void *);
extern u8 D_005C2060[];
extern u8 D_005C206C[];
extern u8 D_005C2074[];

void FUN_002cf6e0(s32 arg0, s32 arg1)
{
  s32 off;
  switch (arg1) {
  case 9:
    off = arg0 * 0x28;
    FUN_00144430(D_005C2060 + off + 0x18);
    *(s32 *)(D_005C206C + off) = 0;
    *(s32 *)(D_005C2074 + off) = 0;
    break;
  }
}
