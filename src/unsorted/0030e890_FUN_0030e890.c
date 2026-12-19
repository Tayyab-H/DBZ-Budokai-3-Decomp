#include "m2c_prelude.h"

typedef struct { f32 f[4]; } Vec;
typedef struct {
    u8 reserved[0x14];
    f32 timer;
    f32 opacity;
    u8 mode;
    u8 reserved_1d;
    u8 continue_fade;
} FadeState;
typedef void (*TaskCallback)(void *);

extern const Vec D_00459140, D_00459150;
extern f32 D_004703BC, D_0047042C, D_00470430;
extern u16 D_00492FCE[];
extern s8 D_004B4B63[];
extern void FUN_0030d7d0(u8 *);
extern void FUN_00136e80(u32, const void *, s32, u64, u64);
extern void append_two_projected_render_records(const f32 *, const f32 *);
extern void flush_render_packet_batch(void);
extern void FUN_002a8f00(void);
extern void FUN_0030e630(void *);
extern void FUN_0030e690(void *);

void FUN_0030e890(void *task_data)
{
    u8 *task = (u8 *)task_data;
    Vec first;
    Vec second;
    FadeState *state = *(FadeState **)(task + 0x30);
    s64 done = 0;
    TaskCallback callback;

    switch (state->mode) {
        case 3:
            state->opacity -= 0.01f * D_004703BC;
            if (state->opacity <= 0.0f) {
                state->opacity = 0.0f;
                state->mode = 4;
            }
            break;
        case 4:
            state->opacity = 0.0f;
            state->timer -= D_004703BC;
            if ((D_00492FCE[D_004B4B63[0] * 92] & 8) || state->timer <= 0.0f) {
                state->mode = 5;
            }
            break;
        case 5:
            state->opacity += 0.01f * D_004703BC;
            if (!(state->opacity < 1.0f)) {
                state->opacity = 1.0f;
                done = 1;
            }
            break;
    }

    FUN_0030d7d0((u8 *)state);
    first = D_00459140;
    second = D_00459150;
    second.f[0] = D_0047042C;
    second.f[1] = D_00470430;
    {
        Vec colour = {0};

        colour.f[3] = state->opacity;
        FUN_00136e80(0x900, &colour, -1, 0x44, 5);
        append_two_projected_render_records(first.f, second.f);
        flush_render_packet_batch();
    }
    if ((s16)done) {
        if (state->continue_fade == 0) {
            state->mode = 9;
            FUN_002a8f00();
            callback = FUN_0030e630;
            *(TaskCallback *)(task + 0x1C) = callback == 0 ? 0 : callback;
        } else {
            state->mode = 6;
            callback = FUN_0030e690;
            *(TaskCallback *)(task + 0x1C) = callback == 0 ? 0 : callback;
        }
    }
}
