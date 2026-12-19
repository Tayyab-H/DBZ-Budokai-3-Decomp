#include "m2c_prelude.h"

M2C_UNK release_pool_block();
extern s32 D_00470938;

void FUN_002e0c40(void) {
    if (D_00470938 != 0) {
        release_pool_block(D_00470938);
        D_00470938 = 0;
    }
}
