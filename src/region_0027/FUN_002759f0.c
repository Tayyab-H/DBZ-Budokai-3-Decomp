#include "m2c_prelude.h"

#include "progress_menu_task.h"

typedef struct {
    MenuTask task;
    u8 before_state[0x10];
    s32 state[3];
} ProgressMenuTaskStorage;

typedef struct {
    s32 item;
    s32 preview;
    s32 unlock_threshold;
    s32 extra;
    u32 flags;
} MenuEntry;

typedef struct {
    s32 motion;
    u8 unused04[4];
    s32 elapsed;
} MenuTrack;

extern u8 *volatile D_00470808;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[], D_00493086[];
extern u16 D_0049308A[], D_004930EA[];
extern s8 D_00452FB0[2][28];
extern u32 D_00452FF0[2][28];
extern f32 D_004E0614[], D_004E0618[];
extern u8 D_0059CA9D[];

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_0026d510(void);
extern void FUN_0026d530(s32, s32);
extern s32 FUN_00272d30(void);
extern void FUN_00274120(void);
extern void FUN_00283bd0(s32);
extern void FUN_00283d00(s32, s32, s32, s32);
extern void FUN_002b5fd0(u64, u8);
extern u32 advance_pseudorandom_state(s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern void FUN_00274a00(MenuTask *);
extern void FUN_00274b40(MenuTask *);
extern void FUN_00275050(u8 *);

#define WORD(base, offset) (*(s32 *)((base) + (offset)))
#define ADVANCE(counter) ((counter) = (s32)((u32)(counter) + 1u))
#define CUE(kind) do { \
    FUN_00143f20(0, 0, D_004E0614[0]); \
    if (!(D_004E0614[0] <= 0.0f)) { \
        FUN_00143d60(0, 0, (kind), 0); \
    } \
} while (0)
#define AUDIO_SEQUENCE(column, kind) do { \
    u8 *record; \
    u32 slot; \
    u32 audio_id; \
    slot = advance_pseudorandom_state(0x20) & 3u; \
    record = D_00470808 + 0x1FC; \
    WORD(record, 0x10) = D_00452FB0[(u8)FUN_0026d510()][(column) + slot]; \
    FUN_0026d530(1, (kind)); \
    audio_id = D_00452FF0[(u8)FUN_0026d510()][(column) + slot]; \
    set_audio_route_gain(1, D_004E0618[0]); \
    set_audio_route_state(1, 0); \
    request_audio_resource_on_route(1, audio_id | 0x20000u, 0); \
} while (0)

void FUN_002759f0(MenuTask *task)
{
    ProgressMenuTaskStorage *storage = (ProgressMenuTaskStorage *)task;
    s32 *task_state = storage->state;
    u8 *scene;
    MenuEntry *entry;
    MenuTrack *track;
    u32 direction;
    u32 pressed;
    s32 page;

    scene = D_00470808;
    ADVANCE(WORD(scene, 0x1D4));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x204));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x234));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x264));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x294));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x2C4));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x3B4));
    FUN_00274120();

    scene = D_00470808;
    page = WORD(scene, 0x60);
    direction = (D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0]);
    pressed = D_00492FCE[0] | D_00493086[0];

    if (pressed & 0x1000) {
        CUE(5);
        if (WORD(D_00470808, 0x5C) > 0) {
            AUDIO_SEQUENCE(20, 5);
        } else {
            AUDIO_SEQUENCE(24, 6);
        }
        task->step.menu = FUN_00274a00 == 0 ? 0 : FUN_00274a00;
        return;
    }

    if (pressed & 0x4000) {
        entry = ((MenuEntry **)(scene + 0x1B8))[WORD(scene, 0x68)];
        if (entry == 0) {
            CUE(6);
        } else if (!(entry->flags & 1)) {
            if (WORD(scene, 0x70) >= entry->unlock_threshold) {
                CUE(0x15);
                scene = D_00470808;
                WORD(scene, 0x2F4) = 0;
                WORD(scene, 0x2EC) = 7;
                WORD(scene, 0x2FC) = 0x30;
                WORD(scene, 0x300) = 0x2F;
                scene = D_00470808;
                WORD(scene, 0x324) = 0;
                WORD(scene, 0x31C) = 0x33;
                scene = D_00470808;
                WORD(scene, 0x354) = 0;
                WORD(scene, 0x34C) = 0x36;
                scene = D_00470808;
                WORD(scene, 0x384) = 0;
                WORD(scene, 0x37C) = 0xA;
                AUDIO_SEQUENCE(8, 2);
                task_state[2] = 1;
                task->step.raw = FUN_00275050 == 0 ? 0 : FUN_00275050;
            } else {
                AUDIO_SEQUENCE(4, 1);
                CUE(6);
            }
            return;
        } else {
            CUE(6);
        }
    }

    if (pressed & 0x8000) {
        scene = D_00470808;
        entry = ((MenuEntry **)(scene + 0x1B8))[WORD(scene, 0x68)];
        if (entry != 0 && entry->item != 0x242) {
            FUN_00283d00(0x3220, entry->preview, 0, 0x11403000);
            FUN_00283bd0(*(entry->preview + (D_0059CA9D + WORD(D_00470808, 0x50) * 0xD680)) == 0);
            task->step.menu = FUN_00274b40 == 0 ? 0 : FUN_00274b40;
        }
        return;
    }

    if (pressed & 1) {
        CUE(3);
        FUN_002b5fd0(((u64)0x804040 << 32) | 0x08040000u, 3);
        direction = 0;
    }

    switch (direction & 0xF0) {
    case 0x10:
        {
            s32 changed;
            s32 next;
            scene = D_00470808;
            next = WORD(scene, 0x68) - 1;
            WORD(scene, 0x68) = next;
            if (next < 0) {
                WORD(D_00470808, 0x68) = 0;
                scene = D_00470808;
                next = WORD(scene, 0x64) - 1;
                WORD(scene, 0x64) = next;
                if (next < 0) {
                    changed = 0;
                    WORD(D_00470808, 0x64) = 0;
                } else {
                    changed = 1;
                }
            } else {
                changed = 1;
            }
            if (changed != 0) {
                CUE(2);
            }
        }
        break;
    case 0x40:
        if (FUN_00272d30() != 0) {
            CUE(2);
        }
        break;
    case 0x80:
        if (--page >= 0) {
            WORD(D_00470808, 0x60) = page;
            WORD(D_00470808, 0x68) = 0;
            WORD(D_00470808, 0x64) = 0;
            CUE(2);
        }
        break;
    case 0x20:
        if (++page < 5) {
            WORD(D_00470808, 0x60) = page;
            WORD(D_00470808, 0x68) = 0;
            WORD(D_00470808, 0x64) = 0;
            CUE(2);
        }
        break;
    }

    scene = D_00470808;
    entry = *(MenuEntry **)(scene + 0x1C8);
    track = (MenuTrack *)(scene + 0x25C);
    if (WORD(scene, 0x64) == 0) {
        if (track->motion == 0x2B) {
            track->motion = 0x2D;
            track->elapsed = 0;
        }
    } else if (track->motion == 0x2D) {
        track->motion = 0x2B;
        track->elapsed = 0;
    }

    track = (MenuTrack *)(D_00470808 + 0x28C);
    if (entry != 0 && entry->preview > 0) {
        if (track->motion == 0x2E) {
            track->motion = 0x2C;
            track->elapsed = 0;
        }
    } else if (track->motion == 0x2C) {
        track->motion = 0x2E;
        track->elapsed = 0;
    }
}
