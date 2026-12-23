#include "m2c_prelude.h"
#include <stddef.h>

typedef struct tcb_record MenuTask;
typedef struct {
    u8 pad0[0x1C];
    void **animation;
} MenuResource;
typedef struct {
    s32 animation;
    s32 pad04;
    s32 frame;
    s32 hidden;
    u8 pad10[0x20];
} MenuTrack;
typedef struct {
    u8 pad0[0x30];
    MenuResource *resource;
    u8 pad34[0x14];
    s32 state;
    u8 pad4C[0xC];
    s32 page, changed;
    s16 mode, sound_flags;
    MenuTrack main_track, page_track, extra_track;
} MenuState;
typedef char LayoutCheck[(offsetof(MenuState,state)==0x48 && offsetof(MenuState,sound_flags)==0x62 &&
                          offsetof(MenuState,main_track)==0x64 && offsetof(MenuState,page_track)==0x94 &&
                          offsetof(MenuState,extra_track)==0xC4 && sizeof(MenuTrack)==0x30)?1:-1];

extern MenuState *D_00470820;
extern f32 D_004703BC, D_004E0614[];
extern u16 D_00492FCE[], D_00493086[];
extern void FUN_00283c20(void);
extern void FUN_00282e10(void);
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 query_render_animation_mask(void *, f32);
extern void FUN_002b5fd0(s64, s32);

static inline void play_menu_cue(s32 cue)
{
    FUN_00143f20(0, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f))
        FUN_00143d60(0, 0, cue, 0);
}

void FUN_002832e0(MenuTask *task)
{
    MenuState *menu = D_00470820;
    s32 *state = &menu->state;
    s32 current = *state;
    MenuTrack *main_track;
    MenuTrack *page_track;
    MenuResource *resource;
    u32 buttons;

    if (current <= 1)
        return;
    if (current == 2) {
        *state = 3;
        return;
    }
    if (current == 6) {
        *state = 7;
        return;
    }
    if (current == 8) {
        FUN_00283c20();
        return;
    }

    if (!(menu->sound_flags & 1)) {
        play_menu_cue(0x15);
        D_00470820->sound_flags |= 1;
    }
    FUN_00282e10();
    D_00470820->main_track.frame = (s32)((u32)D_00470820->main_track.frame + 1u);
    D_00470820->page_track.frame = (s32)((u32)D_00470820->page_track.frame + 1u);
    D_00470820->extra_track.frame = (s32)((u32)D_00470820->extra_track.frame + 1u);

    {
    MenuState *live = D_00470820;
    s32 phase = live->state;
    menu = live;
    main_track = &menu->main_track;
    resource = menu->resource;
    page_track = &menu->page_track;

    if (phase == 7) {
        main_track->animation = menu->page != 0 ? 3 : 4;
        if (query_render_animation_mask(resource->animation[main_track->animation],
                                        (f32)main_track->frame * D_004703BC) == 0xFF)
            D_00470820->state = 8;
        return;
    }
    if (phase == 3) {
        main_track->animation = 2;
        if (query_render_animation_mask(resource->animation[main_track->animation],
                                        (f32)main_track->frame * D_004703BC) == 0xFF) {
            D_00470820->state = 5;
            main_track->animation = 6;
            main_track->frame = 1000;
        }
        return;
    }
    if (phase == 4) {
        if (query_render_animation_mask(resource->animation[main_track->animation],
                                        (f32)main_track->frame * D_004703BC) == 0xFF) {
            MenuState *scene = D_00470820;
            s32 *changed = &scene->changed;
            if (*changed != 0) {
                scene->state = 5;
                D_00470820->page ^= 1;
                D_00470820->changed = 0;
            } else {
                *changed = 1;
                main_track->animation = 6;
                main_track->frame = 0;
                if (D_00470820->page != 0) {
                    page_track->hidden = 0;
                    page_track->animation = 14;
                    page_track->frame = 0;
                } else {
                    page_track->hidden = 1;
                }
            }
        }
        return;
    }

    buttons = D_00492FCE[0] | D_00493086[0];
    if (buttons & 1) {
        FUN_002b5fd0((s64)0x00108000 << 32, 3);
        buttons = 0;
    }
    if ((buttons & 0x1000) || (buttons & 0x4000)) {
        play_menu_cue(5);
        D_00470820->state = 7;
        main_track->frame = 0;
        page_track->frame = 0;
        main_track->animation = 3;
        page_track->animation = 12;
        D_00470820->extra_track.frame = 0;
    }
    if ((buttons & 0x80) || (buttons & 0x20) || (buttons & 0x8000)) {
        play_menu_cue(0x12);
        D_00470820->state = 4;
        D_00470820->main_track.frame = 0;
        D_00470820->page_track.frame = 0;
        main_track->animation = 5;
        if (D_00470820->page == 0) {
            page_track->animation = 13;
            page_track->frame = 0;
        }
    }
    }
}
