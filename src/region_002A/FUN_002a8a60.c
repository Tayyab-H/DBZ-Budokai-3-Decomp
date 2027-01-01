#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef struct FadeTask FadeTask;

typedef struct CampaignContext {
    u8 pad0[8];
    tcb_record *task;
    u8 pad0c[0xec];
    s32 entry_count;
    s32 entry_cursor;
    s32 entries[12];
} CampaignContext;

typedef struct SaveResultRegion { u8 prefix[0x2AF19]; u8 result_count; } SaveResultRegion;

typedef union RecordKeys {
    s128 aligned;
    s32 values[4];
} RecordKeys;

extern u32 D_004E6560[0xAC48];
extern s8 D_00511450[];
extern s16 D_004E05DC[];
extern u8 D_004E066D[];
extern u8 D_00511479[];
extern char D_0046EA88[];
extern const RecordKeys D_00455220;
extern CampaignContext *D_004708D0;

extern void FUN_002a80d0(void);
extern void FUN_002a1f30(void);
extern void FUN_002a1db0(FadeTask *);
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);

void FUN_002a8a60(void)
{
    s16 *status = (s16 *)((u8 *)D_004E6560 + D_00511450[0] * 0x1210 + 0x1270);
    s32 i = 0;
    s32 profile;
    s32 word;
    s32 shift;
    s32 level;
    u32 *base;
    u32 mask;
    RecordKeys keys;
    CampaignContext *ctx;

    do {
        s32 value = *status;
        if (value > 0) {
            *status = (s16)(value & 0xFFF);
        }
        i++;
        status++;
    } while (i < 7);
    FUN_002a80d0();

    base = D_004E6560;
    profile = D_00511450[0];
    word = profile / 16;
    {
        s32 bit=profile % 16;
        shift = bit * 2;
    }
    level = (D_004E6560[word] & (3u << shift)) >> shift;
    mask = 3;
    if ((u32)level < mask) {
        level++;
    }
    {
        u32 increment_bits = (u32)level << shift;
        u32 *entry = base + word;
        *entry = *entry | increment_bits;
    }
    FUN_002a1f30();

    keys = D_00455220;
    i = D_004E05DC[0] - 4;
    if (i >= 0) {
        u8 *save = (u8 *)D_004E6560;
        s32 key = keys.values[i];
        if (D_00511479[key] < D_004E066D[key * 0x28]) {
            save[key + 0x2AF19]++;
            ctx = D_004708D0;
            ctx->entries[ctx->entry_count] = key;
            ctx->entry_count++;
        }
    }
    ctx = D_004708D0;
    ctx->task = register_tcb((void (*)(tcb_record *))FUN_002a1db0, 0, 0x9500, 0x4000, 0, D_0046EA88);
}
