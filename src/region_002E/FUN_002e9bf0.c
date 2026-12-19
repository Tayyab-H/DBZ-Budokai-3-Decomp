#include "m2c_prelude.h"
M2C_UNK FUN_001f0820();
s32 FUN_002e0c70();
M2C_UNK FUN_002e0c90();
s32 FUN_002e0d10();
M2C_UNK FUN_002e0d40();
extern u8 *D_00470950;
void FUN_002e9bf0(void) {
    s32 v = FUN_002e0c70();
    switch (v) {
    case 3: goto c3;
    case 4: goto c4;
    case 0: goto c0;
    case 1:
    case 2: goto c12;
    }
    goto def;
c3:
    return;
c0:
    FUN_002e0d40();
    return;
c12:
    if (FUN_002e0d10() == 1) {
        FUN_002e0c90();
        goto end;
    }
    goto end;
def:
    return;
c4:
    FUN_001f0820();
    M2C_FIELD(D_00470950, s32 *, 0x1C) = 0;
end:
    return;
}
