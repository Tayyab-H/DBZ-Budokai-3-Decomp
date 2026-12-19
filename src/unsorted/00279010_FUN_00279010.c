#include "m2c_prelude.h"

typedef struct SelectionTask SelectionTask;
typedef struct { u32 pad00, accepted, alternate; } SelectionTaskData;
struct SelectionTask {
    u8 pad00[0x1C];
    void (*callback)(SelectionTask *);
    u8 pad20[0x10];
    SelectionTaskData data;
};
typedef struct {
    u32 phase, pad04, tick, pad0C, first, second;
    u8 pad18[0x18];
} SelectionTrack;
typedef struct {
    u8 pad00[0x98];
    SelectionTrack tracks[10];
} SelectionState;
extern SelectionState *volatile D_0047080C;
extern u16 D_00492FD2[], D_00493032[], D_0049308A[], D_004930EA[];
extern u16 D_00492FCE[], D_00493086[];
extern f32 D_004E0614[];
extern void FUN_00277310(void);
extern void FUN_00277010(void);
extern void FUN_00278d40(SelectionTask *);
extern void FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern void set_audio_route_state(s32,s32);

#define CUE(kind) do {     FUN_00143f20(0, 0, D_004E0614[0]);     if (!(D_004E0614[0] <= 0.0f)) FUN_00143d60(0, 0, (kind), 0); } while (0)

#define BEGIN_TRANSITION() do {     scene = D_0047080C;     scene->tracks[6].phase = 6;     scene->tracks[6].first = 22;     scene->tracks[6].second = 21;     scene->tracks[6].tick = 0; } while (0)
#define SET_END_TRACKS(a, b) do {     scene = D_0047080C;     scene->tracks[8].phase = (a);     scene->tracks[8].tick = 0;     scene = D_0047080C;     scene->tracks[9].phase = (b);     scene->tracks[9].tick = 0; } while (0)

void FUN_00279010(SelectionTask *task)
{
    SelectionTaskData *data;
    SelectionState *scene;
    u32 direction, pressed;
    ++D_0047080C->tracks[0].tick;
    ++D_0047080C->tracks[2].tick;
    ++D_0047080C->tracks[3].tick;
    ++D_0047080C->tracks[5].tick;
    ++D_0047080C->tracks[1].tick;
    FUN_00277310();
    ++D_0047080C->tracks[6].tick;
    ++D_0047080C->tracks[8].tick;
    ++D_0047080C->tracks[9].tick;
    ++D_0047080C->tracks[7].tick;
    FUN_00277010();
    data = &task->data;
    direction = (D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0]);
    pressed = D_00492FCE[0] | D_00493086[0];
    if (pressed & 0x1000) {
        BEGIN_TRANSITION();
        SET_END_TRACKS(24, 27);
        data->accepted = 0;
        task->callback = FUN_00278d40 == 0 ? 0 : FUN_00278d40;
        CUE(5);
    }
    if (pressed & 0x4000) {
        u32 phase_a, phase_b, accepted;
        BEGIN_TRANSITION();
        if (data->alternate) {
            phase_a = 24;
            phase_b = 27;
            accepted = 0;
            CUE(5);
        } else {
            phase_a = 25;
            phase_b = 27;
            accepted = 1;
            CUE(3);
        }
        SET_END_TRACKS(phase_a, phase_b);
        data->accepted = accepted;
        task->callback = FUN_00278d40 == 0 ? 0 : FUN_00278d40;
        set_audio_route_state(1, 1);
    } else {
        switch (direction & 0xF0) {
        case 0x10:
            data->alternate ^= 1;
            CUE(2);
            break;
        case 0x40:
            data->alternate ^= 1;
            CUE(2);
            break;
        }
    }
}
