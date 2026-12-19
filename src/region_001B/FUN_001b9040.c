#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state();

void FUN_001b9040(void *arg0) {
    update_character_contact_query_state(arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x17BC) = 0x3E800000;
}
