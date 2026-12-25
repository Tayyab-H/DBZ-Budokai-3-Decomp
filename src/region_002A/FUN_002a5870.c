#include "m2c_prelude.h"
#include <stddef.h>
typedef struct LevelUpState {
    u8 pad00[8];
    void *task;
    u32 flags;
    u8 pad10[0x114];
    s32 exercise_id;
    void *exercise_task;
    s32 exercise_state;
} LevelUpState;
typedef void (*LevelTaskCallback)(void *);
typedef char LevelUpStateLayout[(offsetof(LevelUpState,exercise_id)==0x124 && offsetof(LevelUpState,task)==8) ? 1 : -1];
extern LevelUpState *D_004708D0;
extern s32 D_004708D8, D_004700A0, D_004700A8;
extern const char D_0046EA98[], D_0046EAA8[];
extern void FUN_002a5420(void *), FUN_002a7160(void *);
extern void FUN_002a80d0(void), FUN_0029ac30(void);
extern void FUN_002a94b0(s32);
extern void *register_tcb(LevelTaskCallback, LevelTaskCallback,u32,u32,u32,const char *);

static inline void start_level_exercise(void)
{
    LevelUpState *record = D_004708D0;
    if (record != 0) {
        record->flags |= 1;
        if (record->exercise_id >= 0) {
            record->exercise_task = register_tcb(FUN_002a7160, 0, 0x8000, 0x4000, 0, D_0046EAA8);
            record->exercise_state = 0;
        }
    }
}
void FUN_002a5870(void)
{
    s32 countdown = D_004708D8;
    s32 level = D_004700A0;
    s32 command;
    if (countdown > 0) {
        LevelUpState *record;
        FUN_002a80d0();
        record = D_004708D0;
        FUN_0029ac30();
        record->task = register_tcb(FUN_002a5420, 0, 0x3000, 0x4000, 0, D_0046EA98);
        return;
    }
    command = D_004700A8;
    if (command == -1) {
        if (level != -1) {
            D_004700A0 = -1;
            FUN_002a94b0(level);
            start_level_exercise();
        }
        return;
    }
    switch (command) {
    case (s32)0x40000003:
        D_004700A8 = -1;
        FUN_002a94b0(command);
        start_level_exercise();
        break;
    case (s32)0x40000001:
    case (s32)0x40000005:
        D_004700A8 = -1;
        FUN_002a94b0(command);
        start_level_exercise();
        break;
    case (s32)0x40000000:
    case (s32)0x40000004:
        D_004700A8 = -1;
        FUN_002a94b0(command);
        start_level_exercise();
        break;
    case (s32)0x40000002:
        D_004700A8 = -1;
        FUN_002a94b0(command);
        start_level_exercise();
        break;
    }
}
