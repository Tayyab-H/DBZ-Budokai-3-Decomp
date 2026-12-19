#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern s32 D_0047079C;
extern M2C_UNK D_0058EE50[];
extern M2C_UNK D_0058EE90[];
extern M2C_UNK D_0058EED0[];
extern M2C_UNK D_0058EF10[];

void FUN_00260c40(void) {
    D_0047079C = 0;
    memset_001258f8(&(*D_0058EE50), 0, 0x40);
    memset_001258f8(&(*D_0058EE90), 0, 0x40);
    memset_001258f8(&(*D_0058EED0), 0, 0x40);
    memset_001258f8(&(*D_0058EF10), 0, 0x40);
}
