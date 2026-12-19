#include "m2c_prelude.h"

extern s32 D_0046FD08;

s32 set_pseudorandom_state(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_0046FD08;
    D_0046FD08 = arg0;
    return temp_v0;
}
