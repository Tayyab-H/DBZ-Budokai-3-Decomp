#include "m2c_prelude.h"

typedef struct {
    s32 type;
    s32 present;
    u8 rest[8];
} CardSlot;
extern u8 D_00492E40[0x80];
extern char D_00492D50[];
extern u8 D_00492E10[], D_00492E14[];
#define CARD_BUFFER_SIZE (*(const volatile u32 *)(const void *)D_00492E10)
#define CARD_FLAGS (*(const u16 *)(const void *)D_00492E14)
extern s32 D_004704E8, D_004704EC, D_004704F0, D_004704F4;
extern s32 D_004704F8, D_004704FC;
extern void *volatile D_0047054C;
extern u32 D_00470550;
extern void (*D_0047055C)(s32, s32);
extern void (*D_00470560)(void);
extern s32 sceMcOpen(s32, s32, const char *, s32);
extern void FUN_001a2b90(s32, s32);
extern void FUN_001a30b0(void);

void FUN_001a2f20(s32 command, s32 result)
{
    CardSlot *entry = (CardSlot *)((D_00492E40 + (u32)D_004704E8 * 64u) + (u32)D_004704EC * 16u);
    if (entry->type != 2) {
        D_004704F8 = 3;
        D_00470560 = 0;
        return;
    }
    if (entry->present == 0) {
        D_004704F8 = 3;
        D_00470560 = 0;
        return;
    }
    if (result < -10) {
        D_004704F8 = 3;
        D_00470560 = 0;
        return;
    }
    if (CARD_FLAGS & 0x20) {
        D_004704F8 = 3;
        D_00470560 = 0;
        return;
    }
    if (D_0047054C != 0) {
        if (D_00470550 < CARD_BUFFER_SIZE || CARD_BUFFER_SIZE == 0) {
            D_004704F8 = 3;
            D_00470560 = 0;
            return;
        }
    }
    if (sceMcOpen(D_004704E8, D_004704EC, D_00492D50, 1) == 0) {
        D_004704F0 = 5;
        D_004704F4 = 2;
        D_004704F8 = 1;
        D_004704FC = 0;
        D_0047055C = FUN_001a2b90;
        D_00470560 = FUN_001a30b0;
    } else {
        D_004704F8 = 3;
        D_00470560 = 0;
    }
}
