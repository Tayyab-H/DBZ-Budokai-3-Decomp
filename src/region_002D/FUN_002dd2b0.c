#include "m2c_prelude.h"
#include <stddef.h>

typedef void (*MenuCallback)(void);
typedef struct tcb_record MenuTcb;
typedef struct {
    u8 prefix[0x38];
    void *record38;
    u8 reserved3c[0x10];
    void *record4c, *record50;
    u8 reserved54[0x14];
    void *record68;
    u8 reserved6c[0x2B8];
    MenuTcb *task;
    u8 reserved328[0x14];
    void *cursor_node;
    u32 reserved340;
    MenuCallback handler;
    u32 reserved348;
    MenuCallback animate, render, update;
    u32 reserved358;
    s32 state35c, state360;
    MenuCallback input;
    s32 state368;
    u8 reserved36c[0xC];
    s32 menu_selection, submenu_selection, state380;
    u32 reserved384;
    s32 state388;
    u32 reserved38c;
    s32 state390;
    u8 reserved394[8];
    f32 fade;
} MenuContext;

extern MenuContext *D_00470934;
extern u16 D_00492FCE[], D_00493086[], D_00492FD2[];
extern u16 D_00493032[], D_0049308A[], D_004930EA[];
extern f32 D_004E0614[];
void FUN_002b5fd0(u64, s32);
void FUN_002d2e50(u32);
void FUN_002d33b0(s32, s32 *, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_00143d60(s32, s32, s32, void *);

typedef struct {
    u32 words[34];
} MenuSoundCopy;
typedef union {
    u128 alignment;
    MenuSoundCopy payload;
} MenuSoundData;
typedef struct { s16 values; } MenuIDMap;
typedef struct {
    MenuSoundCopy sound;
    u8 reserved88[4];
    MenuIDMap tags;
} MenuScratchFields;
typedef union {
    u128 alignment;
    MenuScratchFields parts;
} MenuScratch;
extern const MenuSoundData D_00456C80;
extern MenuIDMap D_0047017C;
extern f32 D_004E0618[];
void FUN_002e3f60(s32, s32, s32);
void FUN_002defd0(void);
void FUN_002df5d0(MenuTcb *task);
void FUN_002ddf00(void);
MenuTcb *register_tcb(void (*)(MenuTcb *), void (*)(MenuTcb *), u32, u32, u32, const char *);
extern const char D_0046F398[];
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
s32 request_audio_resource_on_route(s32, u32, s32);

void FUN_002dd2b0(void)
{
    MenuScratch scratch;
    MenuContext *menu = D_00470934;
    u32 repeat;
    u32 buttons = D_00492FCE[0] | D_00493086[0];
    repeat = (D_00492FD2[0] | D_00493032[0]) |
                 (D_0049308A[0] | D_004930EA[0]);
    if (buttons & 1) {
        FUN_002b5fd0(0x0080004000040000ULL, 3);
        return;
    }

    /* On entry the active submenu selector is 0 or 1. */
    scratch.parts.tags = D_0047017C;
    {
        const s8 *indexed_scratch = (const s8 *)&scratch + menu->submenu_selection;
        FUN_002d2e50(indexed_scratch[offsetof(MenuScratchFields, tags)]);
    }
    FUN_002d33b0(repeat, &menu->submenu_selection, 0, 2, 1);

    if (buttons & 0x4000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);
        if (menu->submenu_selection == 0)
            FUN_002e3f60(2, -1, 0);
        else
            FUN_002e3f60(3, -1, 0);
        menu->handler = FUN_002defd0;
        menu->task = register_tcb(FUN_002df5d0, 0, 0x2000, 0x4000, 2, D_0046F398);
    } else if (buttons & 0x1000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        scratch.parts.sound = D_00456C80.payload;
        set_audio_route_gain(1, D_004E0618[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, scratch.parts.sound.words[3] | 0x20000, 0);
        menu = D_00470934;
        menu->state360 = 0;
        menu->state368 = 0;
        menu->state388 = 0;
        menu->submenu_selection = 0;
        menu->handler = FUN_002ddf00;
    }
}


