#include "m2c_prelude.h"

extern s32 D_004704E8, D_004704EC, D_004704F0, D_004704F4;
extern s32 D_004704F8, D_004704FC, D_00470548, D_00470558;
extern void *volatile D_0047054C;
extern void (*D_0047055C)(s32, s32);
extern void (*D_00470560)(void);
extern char D_00492D50[];
extern s32 sceMcOpen(s32, s32, const char *, s32);
extern char *strcpy_00127a88(char *, const char *);
extern void release_pool_block(void *);
extern void FUN_001a2b90(s32, s32);
extern void FUN_001a3250(void);

s32 FUN_001a25a0(s32 port, s32 slot, const char *path, void *buffer, s32 length)
{
    s32 result = sceMcOpen(port, slot, path, 0x202);
    if (result == 0) {
        D_004704E8 = port;
        D_004704EC = slot;
        D_004704F0 = 6;
        D_004704F4 = 2;
        D_004704F8 = 1;
        D_004704FC = 0;
        D_0047055C = FUN_001a2b90;
        D_00470560 = FUN_001a3250;
    } else {
        D_004704F8 = 3;
        D_00470560 = 0;
        return result;
    }
    strcpy_00127a88(D_00492D50, path);
    if (D_0047054C != 0 && D_00470548 != 0) {
        release_pool_block(D_0047054C);
    }
    D_0047054C = buffer;
    D_00470548 = 0;
    D_00470558 = length;
    return result;
}
