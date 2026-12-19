#include "m2c_prelude.h"

typedef struct { s8 group, page, choice[8]; } SavedBank;
typedef struct {
    s16 item0, item1, item2;
    SavedBank bank[2];
    u8 reserved1A[2];
    s16 item1C, item1E, item20;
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
    u8 reserved47A[2];
    s32 item1C, item30;
    f32 item34, item38;
} WorkingOptions;

extern SavedOptions D_004E05DC;
extern WorkingOptions *D_00470934;

void FUN_002de910(void)
{
    SavedOptions *saved = &D_004E05DC;
    WorkingOptions *active = D_00470934;
    s32 count = 0;
    u8 *bank = (u8 *)saved;
    u8 *markers = (u8 *)active;
    u8 *choices = (u8 *)active;

    active->item0 = ((SavedOptions *)bank)->item0;
    active->item2 = ((SavedOptions *)bank)->item2;
    active->item1 = ((SavedOptions *)bank)->item1;
    do {
        *(s32 *)(markers + 0x420) = *(s8 *)(bank + 6);
        *(s32 *)(markers + 0x468) = *(s8 *)(bank + 7);
        *(s32 *)(choices + 0x428) = *(s8 *)(bank + 8);
        *(s32 *)(choices + 0x42C) = *(s8 *)(bank + 9);
        *(s32 *)(choices + 0x430) = *(s8 *)(bank + 10);
        *(s32 *)(choices + 0x434) = *(s8 *)(bank + 11);
        *(s32 *)(choices + 0x438) = *(s8 *)(bank + 12);
        *(s32 *)(choices + 0x43C) = *(s8 *)(bank + 13);
        *(s32 *)(choices + 0x440) = *(s8 *)(bank + 14);
        *(s32 *)(choices + 0x444) = *(s8 *)(bank + 15);
        ++count;
        bank += sizeof(SavedBank);
        markers += 4;
        choices += 0x20;
    } while (count < 2);
    active->item2C = saved->item2C;
    active->item1E = saved->item1E;
    active->item20 = saved->item20;
    active->item24 = (s16)saved->item24;
    active->item28 = (s16)saved->item28;
    active->item1C = saved->item1C;
    active->item30 = saved->item30;
    active->item34 = saved->item34;
    active->item38 = saved->item38;
}
