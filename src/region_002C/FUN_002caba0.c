#include "m2c_prelude.h"

s32 get_character_status_property_value();
extern s32 *D_0047091C;

s32 FUN_002caba0(void) {
    return get_character_status_property_value(*D_0047091C, 8) >= 4;
}
