#include "m2c_prelude.h"

typedef void (*TaskCallback)(void *);
typedef struct {
    u8 padding[0x1C];
    TaskCallback callback;
} SceneTask;

extern s32 D_00470328;
extern f32 D_004E0610[];
extern f32 D_004E0614[];
extern u32 D_00453D20[];
extern u8 D_0046BB50[];
extern u8 D_0046BB60[];
extern s32 D_00511768[];
extern u8 *D_005AA550[];
extern SceneTask *D_005AA5A0[];
extern s32 D_005AA5A8[];
extern s32 D_005AA5C8[];
typedef struct {
    u8 pad0[0x11C0];
    f32 phase_start;
    u8 pad11c4[4];
    f32 phase_end;
} SceneCoordinates;
/* EE scene control references are one native 32-bit link word. */
typedef union {
    u8 *pointer;
    u32 address;
    SceneCoordinates *coordinates;
    s32 signed_address;
} SceneLink;
typedef char SceneLinkIsOneWord[1 - 2 * (sizeof(SceneLink) != 4)];
extern SceneLink D_005AA604[];
extern s32 D_005AA620[];
extern s32 D_005AA630[];
extern SceneLink D_005AA638[];
extern s32 D_005AA63C[];
extern s32 D_005AA640[];
extern s32 D_005AA644[];
extern s32 D_005AA664[];
extern s32 D_005AA66C[];

void release_file_work_reference(void *);
s32 register_tcb(void *, s32, s32, s32, s32, void *);
void FUN_0028eb30(void);
void FUN_0028ea80(void);
void FUN_002a94b0(s32);
void FUN_002bfc50(void);
void FUN_002a8f00(void);
void set_audio_route_gain(s32, f32);
s32 request_audio_resource_on_route(s32, u32, s32);
s32 FUN_00143f20(s32, s32, f32);
s32 FUN_00143d60(s32, s32, s32, s32 *);
void FUN_0029ae60(s32, s32, s8);
void FUN_0029aac0(s32, s32, s8);
void begin_fade_decrement_with_callbacks(s32, s32, s32);
void advance_hyper_control_scene_transition(void *);
void FUN_00295300(void *);

void FUN_002980f0(void *state)
{
    SceneTask *task = (SceneTask *)state;
    s32 i;
    u8 **work;
    s32 scene;
    TaskCallback callback;
    if (D_00470328 != 0)
        return;
    i = 7;
    work = D_005AA550 + 7;
    do {
        release_file_work_reference(work[10]);
        work[10] = 0;
        i++;
        work++;
    } while (i <= 9);
    D_005AA5A8[0] = register_tcb(FUN_0028eb30, 0, 0x9202, 2, 0x20000, D_0046BB50);
    D_005AA5C8[0] = register_tcb(FUN_0028ea80, 0, 0x920A, 2, 0x20000, D_0046BB60);
    scene = *(s32 *)(D_005AA604[0].pointer + 0x11D4);
    if (scene > 0) {
        if (D_00511768[0] > 0)
            FUN_002a94b0(*(s32 *)(D_005AA604[0].pointer + 0x11D8));
        else
            FUN_002a94b0(scene);
        D_00511768[0] = 0;
        D_005AA620[0] = 0;
        D_005AA664[0] = 0;
        D_005AA66C[0] = 0;
        D_005AA640[0] = 0;
        D_005AA63C[0] = 0;
        *(s32 *)(D_005AA604[0].pointer + 0x11D4) = -1;
        *(s32 *)(((u8 *)D_005AA604[0].address) + 0x11D8) = -1;
        D_005AA644[0] = 0;
        if (D_005AA638[0].pointer != 0) {
            f32 start = *(f32 *)(D_005AA638[0].pointer + 0x10);
            {
                const SceneLink *owner = &D_005AA604[0];
                SceneCoordinates *destination = owner->coordinates;
                destination->phase_start = start;
            }
            {
                f32 end = *(f32 *)(((u8 *)D_005AA638[0].address) + 0x18);
                *(f32 *)((u8 *)D_005AA604[0].signed_address + 0x11C8) = end;
            }
        }
        FUN_002bfc50();
        FUN_002a8f00();
        {
            SceneTask *pending_task = D_005AA5A0[0];
            TaskCallback next = advance_hyper_control_scene_transition;
            if (next == 0) next = 0;
            pending_task->callback = next;
        }
        callback = advance_hyper_control_scene_transition;
        if (callback == 0) callback = 0;
        task->callback = callback;
    } else {
        set_audio_route_gain(0, D_004E0610[0]);
        request_audio_resource_on_route(0, D_00453D20[*(s32 *)(D_005AA604[0].pointer + 0x11DC)], 0);
        switch (D_005AA630[0]) {
        case 0:
            break;
        case 1:
            FUN_00143f20(1, 0, D_004E0614[0]);
            if (D_004E0614[0] > 0.0f)
                FUN_00143d60(1, 0, 0xB, 0);
            FUN_0029ae60(0x9100, 0x20000, 0);
            FUN_0029aac0(0x9110, 0x20000, -1);
            break;
        case 2:
            FUN_00143f20(1, 0, D_004E0614[0]);
            if (D_004E0614[0] > 0.0f)
                FUN_00143d60(1, 0, 0xB, 0);
            FUN_0029ae60(0x9100, 0x20000, 1);
            FUN_0029aac0(0x9110, 0x20000, -1);
            break;
        }
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        callback = FUN_00295300;
        task->callback = callback == 0 ? 0 : callback;
        FUN_00295300(task);
    }
}
