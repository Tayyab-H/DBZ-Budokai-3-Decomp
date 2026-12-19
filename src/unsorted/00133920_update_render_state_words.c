#include "m2c_prelude.h"

extern volatile s32 D_0046FD20;
extern volatile s32 D_00470250;

void update_render_state_words(s32 clear, s32 a_set, s32 a_toggle, s32 b_set, s32 b_toggle)
{
    s32 keep = ~clear;
    D_0046FD20 &= keep;
    D_0046FD20 |= a_set;
    D_0046FD20 ^= a_toggle;
    clear = ~clear;
    D_00470250 &= clear;
    D_00470250 |= b_set;
    D_00470250 ^= b_toggle;
}
