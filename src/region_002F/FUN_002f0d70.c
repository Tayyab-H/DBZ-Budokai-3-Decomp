#include "m2c_prelude.h"

typedef struct {
    s8 source_player;
    s8 replay_type;
    s8 secondary_variant;
    s8 flags;
    s8 segment;
    s8 channel[7];
    s32 cursor[3];
    s32 timing[7];
} SelectionPlaybackRequest;

typedef struct {
    u8 unused00[0xB4];
    u8 valid;
    s8 byte_settings[9];
    s16 halfword_settings[15];
    SelectionPlaybackRequest playback;
    u8 *fallback;
    u8 unused114[0x14];
    u16 input[36];
} SelectionMenuState;

typedef void (*SelectionConfirm)(u8 *);
typedef void (*SelectionFallback)(void *);
typedef struct {
    u8 unused00[0x1C];
    union {
        SelectionConfirm confirm;
        SelectionFallback fallback;
    } next;
    u8 unused20[0x10];
    SelectionMenuState *menu;
} SelectionTask;

typedef struct SelectionDecode {
    s16 output[16];
    u16 input[36];
} SelectionDecode;

extern s32 FUN_002f6e00(SelectionDecode *);
extern s32 FUN_002bfee0(s32, s32, s32);
extern void FUN_002bd6b0(void *, s32);
extern void FUN_002bd660(s32, s32);
extern u8 *FUN_002f4b20(s16);
extern void FUN_002f1500(u8 *);
extern void FUN_002f1650(void *);

void FUN_002f0d70(SelectionTask *task)
{
    SelectionMenuState *menu = task->menu;
    SelectionDecode decoded;
    SelectionPlaybackRequest *request;
    s32 copied = 0;
    const u8 *read_row = (const u8 *)menu;
    u8 *write_row = (u8 *)&decoded;

    do {
        *(u16 *)(write_row + 0x20) = *(const u16 *)(read_row + 0x128);
        *(u16 *)(write_row + 0x22) = *(const u16 *)(read_row + 0x12A);
        *(u16 *)(write_row + 0x24) = *(const u16 *)(read_row + 0x12C);
        *(u16 *)(write_row + 0x26) = *(const u16 *)(read_row + 0x12E);
        *(u16 *)(write_row + 0x28) = *(const u16 *)(read_row + 0x130);
        *(u16 *)(write_row + 0x2A) = *(const u16 *)(read_row + 0x132);
        read_row += 12;
        write_row += 12;
        copied += 6;
    } while (copied < 36);

    if (FUN_002f6e00(&decoded) >= 0) {
        SelectionConfirm callback;
        menu->valid = 1;
        menu->byte_settings[0] = (s8)decoded.output[0];
        menu->byte_settings[1] = (s8)decoded.output[1];
        menu->byte_settings[2] = (s8)decoded.output[2];
        menu->byte_settings[3] = (s8)decoded.output[3];
        menu->byte_settings[4] = (s8)decoded.output[4];
        menu->byte_settings[5] = (s8)decoded.output[5];
        menu->byte_settings[6] = (s8)decoded.output[6];
        menu->byte_settings[7] = (s8)decoded.output[7];
        menu->byte_settings[8] = (s8)decoded.output[8];

        menu->halfword_settings[0] = decoded.output[9];
        menu->halfword_settings[1] = decoded.output[10];
        menu->halfword_settings[2] = decoded.output[11];
        menu->halfword_settings[3] = decoded.output[12];
        menu->halfword_settings[4] = decoded.output[13];
        menu->halfword_settings[5] = decoded.output[14];
        menu->halfword_settings[6] = decoded.output[15];
        menu->halfword_settings[7] = -1;
        menu->halfword_settings[8] = -1;
        menu->halfword_settings[9] = -1;
        menu->halfword_settings[10] = -1;
        menu->halfword_settings[11] = -1;
        menu->halfword_settings[12] = -1;
        menu->halfword_settings[13] = -1;
        menu->halfword_settings[14] = -1;
        {
            s8 segment = menu->byte_settings[1];
            menu->byte_settings[1] = segment < 100 ? segment : 99;
        }

        request = &menu->playback;
        request->source_player = menu->byte_settings[0];
        request->replay_type = request->source_player;
        request->secondary_variant = 0;
        request->flags = 0;
        request->channel[0] = menu->byte_settings[2];
        request->channel[1] = menu->byte_settings[3];
        request->channel[2] = menu->byte_settings[4];
        request->channel[3] = menu->byte_settings[5];
        request->channel[4] = menu->byte_settings[6];
        request->channel[5] = menu->byte_settings[7];
        request->channel[6] = menu->byte_settings[8];
        request->segment = menu->byte_settings[1];
        request->cursor[0] = 0;
        request->cursor[1] = 0;
        request->cursor[2] = 0;
        request->timing[0] = menu->halfword_settings[0];
        request->timing[1] = menu->halfword_settings[1];
        request->timing[2] = menu->halfword_settings[2];
        request->timing[3] = menu->halfword_settings[3];
        request->timing[4] = menu->halfword_settings[4];
        request->timing[5] = menu->halfword_settings[5];
        request->timing[6] = menu->halfword_settings[6];

        FUN_002bfee0(request->replay_type, request->flags, 1);
        FUN_002bd6b0(request, 0);
        FUN_002bd660(0x5000, 0x80000);
        callback = FUN_002f1500;
        if (FUN_002f1500 == 0)
            callback = 0;
        task->next.confirm = callback;
    } else {
        menu->fallback = FUN_002f4b20(3);
        task->next.fallback = FUN_002f1650 == 0 ? (SelectionFallback)0 : FUN_002f1650;
    }
}


