#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
extern M2C_UNK D_00495700[];
extern M2C_UNK D_00495740[];
extern M2C_UNK D_00495780[];
extern M2C_UNK D_004957C0[];
extern M2C_UNK D_00495800[];
extern M2C_UNK D_00495900[];

void FUN_001a48c0(void) {
    memcpy_00125740(&(*D_00495780), &(*D_00495700), 0x40);
    memcpy_00125740(&(*D_004957C0), &(*D_00495740), 0x40);
    memcpy_00125740(&(*D_00495900), &(*D_00495800), 0x100);
}
