#include "m2c_prelude.h"

M2C_UNK set_audio_route_state();

s32 FUN_002abb80(void *arg0, void *arg1) {
    set_audio_route_state(*M2C_FIELD(arg1, s32 **, 0x2C), 0);
    return 1;
}
