#include "m2c_prelude.h"

void mark_character_auxiliary_resources_active(u8 *arg0) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s8 *, 0x41) = 1;
    }
}
