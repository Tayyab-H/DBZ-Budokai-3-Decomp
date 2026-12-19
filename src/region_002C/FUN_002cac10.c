#include "m2c_prelude.h"

s32 get_character_status_property_value();
extern s32 *D_0047091C;

s32 FUN_002cac10(void) {
    return get_character_status_property_value(*D_0047091C, 0x12) > 0;
}
