#include "m2c_prelude.h"

typedef struct { s32 frame; u8 tail[0x2C]; } MenuTrackClock;
typedef struct {
    u8 prefix[0x1D4];
    MenuTrackClock tracks[6];
    u8 gap[0xC0];
    s32 global_clock;
} MenuScene;
#include "progress_menu_task.h"

extern MenuScene *volatile D_00470808;
extern void FUN_00274120(void);
extern s32 FUN_00283bf0(void);
extern void FUN_00283c20(void);
extern void FUN_002759f0(MenuTask *);

#define ADVANCE(counter) ((counter) = (s32)((u32)(counter) + 1u))

void FUN_00274b40(MenuTask *task)
{
    MenuScene *scene;
    scene = D_00470808;
    ADVANCE(scene->tracks[0].frame);
    scene = D_00470808;
    ADVANCE(scene->tracks[1].frame);
    scene = D_00470808;
    ADVANCE(scene->tracks[2].frame);
    scene = D_00470808;
    ADVANCE(scene->tracks[3].frame);
    scene = D_00470808;
    ADVANCE(scene->tracks[4].frame);
    scene = D_00470808;
    ADVANCE(scene->tracks[5].frame);
    scene = D_00470808;
    ADVANCE(scene->global_clock);
    FUN_00274120();
    if (FUN_00283bf0() == 8) {
        task->step.menu = FUN_002759f0 == 0 ? 0 : FUN_002759f0;
        FUN_00283c20();
    }
}
