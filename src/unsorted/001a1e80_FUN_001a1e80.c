#include "m2c_prelude.h"

s32 sceMcInit(void);
s32 sceMtapPortOpen_001a1b78(s32);
s32 printf_00126b00(const char *, ...);
void *memset_001258f8(void *, s32, u32);

extern char D_004680C0[];
extern s32 D_004704D8, D_004704E0[2];
extern s32 D_004704E8, D_004704EC, D_004704F0, D_004704F4;
extern s32 D_004704F8, D_004704FC, D_00470500, D_00470504, D_00470508;
extern void *D_0047054C;
extern void (*D_00470560)(void);
extern u32 D_00470564;
extern u8 D_00492E40[0x80];

void FUN_001a1e80(void)
{
    s32 port;
    if (sceMcInit() != 0) {
        printf_00126b00(D_004680C0);
        D_004704D8 = 0;
        return;
    }

    D_004704D8 = 2;
    if (D_00470564 & 4)
        sceMtapPortOpen_001a1b78(2);
    if (D_00470564 & 8)
        sceMtapPortOpen_001a1b78(3);
    for (port = 0; port < 2; ++port)
        D_004704E0[port] = 4;
    D_004704E8 = 0;
    D_004704EC = 0;
    D_004704F0 = 0;
    D_004704F4 = 0;
    D_004704F8 = 0;
    D_004704FC = 0;
    D_00470560 = 0;
    D_0047054C = 0;
    D_00470504 = 0;
    D_00470508 = 0;
    D_00470500 = 1;
    memset_001258f8(D_00492E40, 0, 0x80);
}
