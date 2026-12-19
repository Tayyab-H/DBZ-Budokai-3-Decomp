#include "m2c_prelude.h"

extern M2C_UNK D_00450160[];

void FUN_00240ff0(s32 arg0, s32 arg1) {
    ((M2C_UNK (*)())(*(s32 *)((u8 *)D_00450160 + (arg1 * 4))))();
}
