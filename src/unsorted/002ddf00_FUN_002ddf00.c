#include "m2c_prelude.h"
#include <stddef.h>

typedef void (*MenuCallback)(void);
typedef struct MenuTcb MenuTcb;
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
void FUN_002d2e50(s32);
void FUN_002d33b0(u32, s32 *, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_00143d60(s32, s32, s32, void *);

extern s8 D_004B4B63[];
extern volatile f32 D_00470170;
extern volatile s16 D_00470174;
void FUN_002d9a50(void);
void FUN_002d95f0(void);
void FUN_002d9de0(void);
void FUN_002ddca0(void);
void FUN_002d8d00(void);
void FUN_002de460(void);
void FUN_002d8c00(void);
void FUN_002c0470(void *, f32 *);
void FUN_002c0490(void *, s32);
void cleanup_audio_routes(s32);
void set_render_record_value(void *, s32, f32);

typedef struct { f32 first; s16 last; } MenuIDs;
typedef struct { f32 position[4]; u8 pad[8]; MenuIDs ids; } DispatchScratch;

void FUN_002ddf00(void)
{
    DispatchScratch scratch;
    s32 initial;
    u32 repeat;
    u32 buttons;
    MenuContext *menu = D_00470934;
    buttons = D_00492FCE[0] | D_00493086[0];
    initial = menu->menu_selection;
    repeat = (D_00492FD2[0] | D_00493032[0]) |
                 (D_0049308A[0] | D_004930EA[0]);

    if (buttons & 1) {
        FUN_002b5fd0(0x0100004000040000ULL, 3);
        return;
    }

    if (buttons & 0x4000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);
        switch (initial) {
        case 2:
            menu->state35c = 0;
            set_render_record_value(menu->record68, 1, 0.0f);
            set_render_record_value(menu->record4c, 1, 0.0f);
            set_render_record_value(menu->record50, 1, 0.0f);
            set_render_record_value(menu->record38, 1, 0.0f);
            menu->render = FUN_002d9a50;
            menu->update = FUN_002d95f0;
            if (D_00492FCE[D_004B4B63[0] * 0x5C] & 0x4000)
                menu->state380 = 0;
            else
                menu->state380 = 1;
            menu->animate = FUN_002d9de0;
            /* The shared next case only clears the record again for choice 3. */
        case 3:
            if (initial == 3) {
                set_render_record_value(menu->record38, 1, 0.0f);
                menu->fade = 60.0f;
            }
        case 0:
        case 1:
        case 4:
            {
                menu->state388 = 0;
                menu->state390 = 0;
                menu->handler = FUN_002ddca0;
                menu->input = FUN_002d8d00;
                menu = D_00470934;
                scratch.position[0] = 415.0f;
                scratch.position[1] = 380.0f;
                scratch.position[2] = 0.0f;
                scratch.position[3] = 1.0f;
                FUN_002c0470(menu->cursor_node, scratch.position);
                FUN_002c0490(menu->cursor_node, -1);
                cleanup_audio_routes(1);
            }
            return;
        case 5:
            set_render_record_value(menu->record38, 1, 0.0f);
            FUN_002de460();
            cleanup_audio_routes(1);
            return;
        default:
            break;
        }
    }

    if (buttons & 0x1000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        FUN_002de460();
    } else {
        FUN_002d33b0(repeat, &menu->menu_selection, 0, 6, 1);
        if (initial != menu->menu_selection) {
            FUN_002d8c00();
            cleanup_audio_routes(1);
        }
        {
            s16 last = D_00470174;
            f32 first = D_00470170;
            MenuIDs *ids = &scratch.ids;
            ids->first = first;
            ids->last = last;
        }
        {
            const s8 *slot = (const s8 *)&scratch + menu->menu_selection;
            FUN_002d2e50(slot[offsetof(DispatchScratch, ids)]);
        }
    }
}




