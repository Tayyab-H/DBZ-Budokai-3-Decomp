#include "m2c_prelude.h"

M2C_UNK cleanup_audio_routes();
extern void *D_004708CC;

void FUN_002a13c0(s32 arg0) {
    s32 var_s0;

    var_s0 = 1;
    M2C_FIELD(D_004708CC, s32 *, 0x30) = arg0;
    do {
        cleanup_audio_routes(var_s0);
        var_s0 += 1;
    } while (var_s0 < 4);
}
