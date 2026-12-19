#include "m2c_prelude.h"

typedef struct {
    s8 group, page, choice[8];
} SavedControlBank;

typedef struct {
    s16 item0, item1, item2;
    SavedControlBank bank[2];
    u8 reserved1A[4];
    s16 item1E, item20;
    u8 reserved22[2];
    s32 item24, item28;
    s16 item2C;
    u8 reserved2E[2];
    s32 item30;
    f32 item34, item38;
} SavedOptions;

typedef struct {
    u8 prefix[0x41A];
    s16 item0, item2, item1;
    s32 group[2];
    s32 choice[2][8];
    s32 page[2];
    s16 item2C, item1E, item20, item24, item28;
    u8 reserved47A[6];
    s32 item30;
    f32 item34, item38;
} WorkingOptions;

extern SavedOptions D_004E05DC;
extern WorkingOptions *D_00470934;

s32 FUN_002de2c0(void)
{
    WorkingOptions *active = D_00470934;
    SavedOptions *saved;
    s32 changes = 0;
    s32 i, j;

    if ((saved = &D_004E05DC)->item0 != active->item0) changes++;
    if (saved->item1 != active->item1) changes++;
    if (saved->item2 != active->item2) changes++;
    for (i = 0; i < 2; i++) {
        SavedControlBank *bank = &saved->bank[i];
        if (bank->group != active->group[i]) changes++;
        if (bank->page != active->page[i]) changes++;
        for (j = 0; j < 8; j++) {
            if (bank->choice[j] != active->choice[i][j]) changes++;
        }
    }
    if (saved->item2C != active->item2C) changes++;
    if (saved->item1E != active->item1E) changes++;
    if (saved->item20 != active->item20) changes++;
    if (saved->item24 != active->item24) changes++;
    if (saved->item28 != active->item28) changes++;
    if (saved->item30 != active->item30) changes++;
    if (saved->item34 != active->item34) changes++;
    if (saved->item38 != active->item38) changes++;
    return changes;
}
