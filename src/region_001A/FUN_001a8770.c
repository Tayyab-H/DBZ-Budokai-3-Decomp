#include "m2c_prelude.h"

extern u8 D_004681B0[];

void FUN_001a8770(s32 arg0, s32 arg1) {
    ((M2C_UNK (*)())(*(s32 *)(D_004681B0 + (arg0 * 4))))(arg1);
}
