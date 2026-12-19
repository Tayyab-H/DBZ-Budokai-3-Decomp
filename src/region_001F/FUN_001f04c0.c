#include "m2c_prelude.h"

extern s64 D_00511440[2];

s64 FUN_001f04c0(s32 arg0) {
    return D_00511440[0] & (1 << arg0);
}
