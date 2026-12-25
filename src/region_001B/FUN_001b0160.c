#include "m2c_prelude.h"
#include <stdint.h>

typedef void (*PhaseHook)(void);
typedef struct SceneTask SceneTask;
struct SceneTask { u8 prefix[0x30]; s32 phase; };
typedef struct {
    u8 prefix[0x88D8];
    s32 actor_count;
    u8 gap[0x1C];
    s32 mode;
    u8 gap2[0x74];
    u32 clock_word;
    u8 gap3[0x138];
    u8 ready;
} SceneState;

extern SceneState *D_00470570;
extern PhaseHook D_00468270[], D_004682B0[], D_004682E0[];
extern const char D_004683A8[], D_004683B8[], D_004683D0[];
extern const char D_004683E0[], D_004683F0[], D_00468400[];
extern void begin_fade_decrement_with_callbacks(s32, PhaseHook, void (*)(f32));
extern SceneTask *register_tcb(u32, u32, u32, u32, u32, const char *);
extern void retire_tcb_record(SceneTask *);
extern void set_gs_display_output_option(s32);
extern void FUN_001affa0(void);
extern void FUN_001afdf0(void);
extern void FUN_001afd60(void);
extern void FUN_001afc50(void);
extern void FUN_001af9a0(void);
extern void FUN_001af980(void);

#define CALLBACK_ADDRESS(fn) ((u32)(uintptr_t)(fn))

void FUN_001b0160(SceneTask *task)
{
    SceneState *scene;
    s32 *phase_index;
    PhaseHook phase;
    PhaseHook *init;
    phase_index = &task->phase;
    phase = D_00468270[*phase_index];
    scene = D_00470570;
    if (phase) {
        phase();
        ++*phase_index;
        return;
    }

    *phase_index = 0;
    scene->clock_word = 0;
    scene->ready = 1;
    {
        PhaseHook callback = D_004682B0[0];
        init = D_004682B0;
        if (callback) {
            do {
                callback();
                ++init;
                callback = *init;
            } while (callback);
        }
    }
    begin_fade_decrement_with_callbacks(10, 0, 0);
    register_tcb(CALLBACK_ADDRESS(FUN_001affa0), 0, 0x4100, 0x20, 0x80000002, D_004683A8);
    register_tcb(CALLBACK_ADDRESS(FUN_001afdf0), 0, 0x3000, 0x20, 0x80000004, D_004683B8);
    register_tcb(CALLBACK_ADDRESS(FUN_001afd60), 0, 0x3F00, 0x20, 0x80000004, D_004683D0);
    register_tcb(CALLBACK_ADDRESS(FUN_001afc50), 0, 0x3900, 0x20, 0x80000004, D_004683E0);
    register_tcb(CALLBACK_ADDRESS(FUN_001af9a0), 0, 0x9F10, 0x20, 0x80000002, D_004683F0);
    if (D_00470570->actor_count > 2)
        register_tcb(CALLBACK_ADDRESS(FUN_001af980), 0, 0x9FF0, 0x20, 0x80000004, D_00468400);
    D_004682E0[D_00470570->mode]();
    set_gs_display_output_option(0);
    retire_tcb_record(task);
}
