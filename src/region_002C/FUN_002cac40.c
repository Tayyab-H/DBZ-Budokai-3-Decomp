#include "m2c_prelude.h"

s32 get_character_status_property_value();
extern void **D_0047091C;

s32 FUN_002cac40(void) {
    if (get_character_status_property_value(M2C_FIELD(*D_0047091C, s32 *, 0x1354), 0x12) > 0) {
        return 2;
    }
    return 0;
}
