#include "m2c_prelude.h"

M2C_UNK register_planet_callback_record();

s32 FUN_00252ec0(void *arg0, void *arg1) {
    register_planet_callback_record(*M2C_FIELD(arg1, s32 **, 0x2C));
    return 1;
}
