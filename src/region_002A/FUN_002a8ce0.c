#include "m2c_prelude.h"
void FUN_001f0510(s32);
void FUN_00298da0(void);
void FUN_00298cc0(s32, s32, s32, void *, float);
void *memset_001258f8(void *, s32, s32);
typedef struct { s32 values[38]; } Table;
extern Table D_004546E0;
typedef struct { s32 x[4]; } Vec;
extern Vec D_004546D0;
extern u8 D_004E6560[];

void FUN_002a8ce0(s32 arg0, u8 *arg1)
{
    Vec spD0;
    Table table;
    s16 *p;
    s32 i;
    memset_001258f8(arg1, 0, 0x80);
    table = D_004546E0;
    *(s32 *)(arg1 + 0x11D4) = arg0 + (table.values[arg0] << 16);
    *(s32 *)(arg1 + 0x11DC) = 0;
    FUN_001f0510(arg0);
    if ((*(s32 *)(arg1 + 0x11D4) >> 16) != 0x66) {
        arg1[0x11E0] = 0;
    } else {
        arg1[0x11E0] = 1;
    }
    arg1[0x11E1] = arg0;
    arg1[0x11E2] = 0;
    arg1[0x11E3] = 0;
    arg1[0x11E4] = 0;
    arg1[0x11E5] = 0;
    arg1[0x11E6] = 0;
    p = (s16 *)(D_004E6560 + arg0 * 0x1210 + 0x1270);
    for (i = 0; i < 7; i++, p++) {
        if (*p > 0) *p = *p & 0xFFF;
    }
    spD0 = D_004546D0;
    FUN_00298da0();
    FUN_00298cc0(*(s32 *)(arg1 + 0x11D4), 0, 0, &spD0, 1500.0f);
}
