#include "m2c_prelude.h"
typedef struct Task Task;
typedef void (*TaskCallback)(Task *);
struct Task { u8 a[0x1c]; TaskCallback callback; };
extern s32 D_004705F8,D_004705FC,D_00470600,D_00470604;
extern s8 D_004B4B40[],D_004B4BB1[],D_004B4BB2[];
extern void initialize_game_mode_runtime(s32);
extern void continue_game_mode_dispatch_after_2e2210(Task *);
extern void FUN_002ea080(void);
void finish_game_mode_dispatch_after_2ea080(Task *task) {
    s32 initialized;
    if (D_004B4BB1[0]!=0) {
        initialize_game_mode_runtime(D_004B4BB2[0]);
        initialized=1;
    } else {
        initialized=0;
    }
    if (initialized==0 && D_004705F8!=0) {
        s32 mode=D_00470600;
        s32 next=D_00470604;
        D_004705F8=0;
        D_004705FC=0;
        D_004B4B40[0]=(s8)mode;
        D_00470600=next;
        D_00470604=-1;
        task->callback=continue_game_mode_dispatch_after_2e2210==0 ? (TaskCallback)0 : continue_game_mode_dispatch_after_2e2210;
        FUN_002ea080();
    }
}