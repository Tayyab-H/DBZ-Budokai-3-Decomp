#include "m2c_prelude.h"

M2C_UNK FUN_001e9d10();
M2C_UNK FUN_001e9ee0();
M2C_UNK reset_character_audio_resource_requests();
M2C_UNK reset_character_audio_route_gains();
extern void FUN_001b0380();

void FUN_001b03e0(void *arg0) {
    void *var_v1;

    FUN_001e9d10();
    reset_character_audio_resource_requests(1);
    reset_character_audio_route_gains(1);
    FUN_001e9ee0();
    var_v1 = (void *)&FUN_001b0380;
    if (&FUN_001b0380 == NULL) {
        var_v1 = NULL;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
}
