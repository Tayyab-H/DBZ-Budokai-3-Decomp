#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state();

void FUN_001b6ec0(void *arg0) {
    *(u32 *)((u8 *)arg0 + 0x17BC) = 0x3ECCCCCD;
    update_character_contact_query_state(arg0, 0);
}
