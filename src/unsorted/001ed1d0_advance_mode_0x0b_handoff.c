#include "m2c_prelude.h"

typedef struct ModeTask ModeTask;
typedef void (*ModeCallback)(ModeTask *);
struct ModeTask {
    u8 prefix[0x1C];
    ModeCallback callback;
};

void initialize_game_mode_runtime(s32 mode);
extern s32 D_004705F8, D_004705FC, D_00470600, D_00470604;
extern s8 D_004B4B40[], D_004B4BB1[], D_004B4BB2[];
void follow_mode_0x0c_request(ModeTask *);
void FUN_003070a0(void);

void advance_mode_0x0b_handoff(ModeTask *task)
{
    s32 initialized;
    s32 previous, next;
    if (D_004B4BB1[0] != 0) {
        initialize_game_mode_runtime(D_004B4BB2[0]);
        initialized = 1;
    } else {
        initialized = 0;
    }
    if (!initialized && D_004705F8 != 0) {
        previous = D_00470600;
        next = D_00470604;
        D_004705F8 = 0;
        D_004705FC = 0;
        D_004B4B40[0] = (s8)previous;
        D_00470600 = next;
        D_00470604 = -1;
        task->callback = follow_mode_0x0c_request == 0 ? (ModeCallback)0 : follow_mode_0x0c_request;
        FUN_003070a0();
    }
}