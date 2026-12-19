#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern s32 D_00470130;
extern s32 D_005BD260[];
extern s32 D_005BD264[];
extern s32 D_005BD268[];
extern s32 D_005BD26C[];
extern s32 D_005BD270[];

void FUN_002ca4a0(void) {
    memset_001258f8(D_00470130, 0, 0x4D90);
    (*D_005BD270) = 0;
    (*D_005BD26C) = 0;
    (*D_005BD268) = 0;
    (*D_005BD264) = 0;
    (*D_005BD260) = 0;
}
