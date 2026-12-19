#include "m2c_prelude.h"

typedef struct {
    s8 selected;
    s8 bytes[7];
    u32 ticks;
} SectionInfo;

typedef struct MenuState MenuState;
typedef struct MenuTask MenuTask;
typedef void (*MenuStep)(MenuTask *);
typedef struct ChoiceTask ChoiceTask;
struct MenuState {
    u8 pad0[8];
    ChoiceTask *choice;
    u8 pad0C[10];
    s8 bytes[7];
    s8 selected;
    u8 pad1E[10];
    u32 ticks;
    u32 remaining;
};

struct MenuTask {
    u8 pad0[0x1C];
    MenuStep step;
    u8 pad20[16];
    MenuState *state;
};

void FUN_003077e0(MenuState *);
s32 FUN_0027daf0(ChoiceTask *, SectionInfo *);
s16 FUN_0027dae0(ChoiceTask *);
s8 FUN_0027dab0(ChoiceTask *);
s8 FUN_0027daa0(ChoiceTask *);
void FUN_0027db20(ChoiceTask *);
void FUN_0027ddc0(ChoiceTask *);
void FUN_002f0640(void);
void FUN_001f0830(s32, s32);
void FUN_001f0810(s32, s32);
void D_003081E0(MenuTask *);
void FUN_00308130(MenuTask *);
extern const u32 *D_00455760[];
extern u16 D_005C4126[];
extern s8 D_004B4B63[];
extern u16 D_00492FCE[];

void FUN_003081f0(MenuTask *task)
{
    MenuState *state;
    SectionInfo info;
    state = task->state;
    FUN_003077e0(state);
    if (FUN_0027daf0(state->choice, &info)) {
        long section = FUN_0027dae0(state->choice);
        const s8 *digits = info.bytes;
        u32 idx, ticks, value, remaining;
        state->bytes[0] = digits[0];
        state->bytes[1] = digits[1];
        state->bytes[2] = digits[2];
        state->bytes[3] = digits[3];
        state->bytes[4] = digits[4];
        state->bytes[5] = digits[5];
        state->bytes[6] = digits[6];
        state->selected = info.selected;
        state->ticks = info.ticks;
        ticks = state->ticks;
        idx = (u8)state->selected;
        if ((s8)section == 0x26) {
            remaining = 0;
        } else {
            value = D_00455760[(s8)section][(u8)idx];
            remaining = value == 0 ? 0 : value - ticks;
        }
        state->remaining = remaining;
        D_005C4126[0] = (u16)section;
    }
    if (FUN_0027dab0(state->choice) == 4) {
        u16 flags = D_00492FCE[D_004B4B63[0] * 0x5C];
        if (flags & 0x1000) {
            MenuStep step;
            FUN_0027db20(state->choice);
            FUN_001f0830(0x17, 0);
            FUN_001f0810(0xA, 0);
            step = (D_003081E0 == 0) ? 0 : D_003081E0;
            task->step = step;
            return;
        }
    }
    if (FUN_0027daa0(state->choice) == 1) {
        MenuStep step;
        FUN_002f0640();
        FUN_0027ddc0(state->choice);
        step = FUN_00308130;
        if (step == 0)
            step = 0;
        task->step = step;
    }
}
