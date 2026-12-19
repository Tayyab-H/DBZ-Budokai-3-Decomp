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
void follow_mode_0x02_request(ModeTask *);
void FUN_002e8400(void);

void finish_game_mode_dispatch_after_2e8400(ModeTask *task)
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
        task->callback = follow_mode_0x02_request == 0 ? (ModeCallback)0 : follow_mode_0x02_request;
        FUN_002e8400();
    }
}