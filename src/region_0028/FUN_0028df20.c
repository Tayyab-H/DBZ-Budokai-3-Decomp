#include "m2c_prelude.h"

M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 D_00470048;
extern s32 D_00470838;
extern s32 D_0047083C;
extern s32 D_00470848;
extern s32 D_00470884;
extern s32 D_0047088C;
extern s32 D_00470890;
extern s32 D_0047089C;
extern s32 D_004708A0;

void FUN_0028df20(void) {
    if (D_0047088C != 0) {
        retire_tcb_record(D_0047088C);
    }
    if (D_00470890 != 0) {
        retire_tcb_record(D_00470890);
    }
    if (D_0047089C != 0) {
        release_pool_block(D_0047089C);
    }
    if (D_004708A0 != 0) {
        release_pool_block(D_004708A0);
    }
    D_00470848 = 0;
    D_0047088C = 0;
    D_00470048 = -1;
    D_00470890 = 0;
    D_00470884 = 0;
    D_0047089C = 0;
    D_004708A0 = 0;
    D_00470838 = 0;
    D_0047083C = 0;
}
