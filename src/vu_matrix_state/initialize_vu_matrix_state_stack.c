#include "m2c_prelude.h"

extern M2C_UNK *D_004702E0;
extern s32 D_004702E4;
extern M2C_UNK D_0047D7C0[];

void initialize_vu_matrix_state_stack(void) {
    D_004702E4 = 0;
    D_004702E0 = D_0047D7C0;
}
