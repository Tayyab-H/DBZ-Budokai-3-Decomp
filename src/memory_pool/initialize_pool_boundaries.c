#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern void *D_004702B8;
extern void *D_004702BC;
extern s32 D_004702C0;
extern s32 D_004702C4;
extern s32 D_004702C8;
extern s32 D_004702D0;
extern s32 D_004702D4;

void initialize_pool_boundaries(void) {
    memset_001258f8(D_004702B8, 0, 0x20);
    M2C_FIELD(D_004702B8, s32 *, 0) = (s32) D_004702D0;
    M2C_FIELD(D_004702B8, void **, 0x18) = (void *) D_004702BC;
    M2C_FIELD(D_004702B8, s32 *, 0x1C) = 0xD2ACD2AC;
    memset_001258f8(D_004702BC, 0, 0x20);
    M2C_FIELD(D_004702BC, s32 *, 0) = 0xD2ACD2AC;
    M2C_FIELD(D_004702BC, void **, 8) = (void *) D_004702B8;
    D_004702C0 = 0;
    D_004702C4 = 0;
    D_004702C8 = 0;
    D_004702D4 = 0;
}
