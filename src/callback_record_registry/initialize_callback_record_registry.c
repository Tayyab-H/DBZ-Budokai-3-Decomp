#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern s32 D_0047062C;
extern M2C_UNK D_00511770[];
extern M2C_UNK D_0051C770[];
extern M2C_UNK D_0051CB70[];
extern M2C_UNK D_0051CB94[4];
extern M2C_UNK D_0051CC20[];
extern M2C_UNK D_0051CC48[4];

void initialize_callback_record_registry(void) {
    D_0047062C = 0;
    memset_001258f8(&(*D_00511770), 0, 0xB000);
    memset_001258f8(&(*D_0051C770), 0, 0x400);
    memset_001258f8(&(*D_0051CB70), 0, 0xB0);
    memset_001258f8(&(*D_0051CC20), 0, 0xB0);
    D_0051CB94[0] = (M2C_UNK)D_0051CC20;
    D_0051CC48[0] = (M2C_UNK)D_0051CB70;
}
