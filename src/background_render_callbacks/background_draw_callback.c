#include "m2c_prelude.h"

M2C_UNK dispatch_record_word_14_when_no_0x880f_flags_set();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
extern u8 *D_00470570;
extern s32 D_0051CD2C[];

void background_draw_callback(void) {
    if (M2C_FIELD(D_00470570, s8 *, 0x8975) != 1) {
        push_vu_register_state(0);
        if ((*D_0051CD2C) & 1) {
            dispatch_record_word_14_when_no_0x880f_flags_set();
        }
        pop_vu_register_states(1);
    }
}
