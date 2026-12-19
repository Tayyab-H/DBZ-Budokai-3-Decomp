#include "m2c_prelude.h"

M2C_UNK FUN_002e9970();
extern void *D_00470958;
extern void FUN_002e9900();

void FUN_002ea330(void) {
    void *temp_s0;

    temp_s0 = D_00470958;
    FUN_002e9970(0, 4);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x24) = (void *)FUN_002e9900;
}
