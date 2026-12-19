#include "m2c_prelude.h"
#include <stddef.h>

typedef struct ChallengeScene {
    u8 pad00[0x11E1];
    s8 first, second, secondary;
    u8 pad11E4[3];
    s8 option, flags[7];
    u8 pad11EF;
    s16 conditions[7];
    u8 pad11FE[2];
    u32 scene_resource;
} ChallengeScene;
typedef struct ChallengeSettings {
    s8 mode, first, secondary, second;
    s8 option, flags[7];
    u32 scene_resource;
    s32 queued_resource_count;
    u32 reserved;
    s32 conditions[7];
} ChallengeSettings;
typedef struct ChallengeRequest {
    u8 pad00[0x10];
    s32 mode, enabled;
    u8 pad18[0x18];
} ChallengeRequest;
typedef void (*ChallengeCallback)(void);
typedef struct ChallengeTask {
    u8 pad00[0x1C];
    ChallengeCallback callback;
} ChallengeTask;

typedef char ChallengeSceneLayout[(offsetof(ChallengeScene, scene_resource)==0x1200 &&
    offsetof(ChallengeSettings, conditions)==0x18 && offsetof(ChallengeTask,callback)==0x1C) ? 1 : -1];

extern ChallengeScene *volatile D_005AA604[];
extern const volatile s8 D_00511450[];
extern const s32 *D_00455760[];
extern s32 D_004708D8;
extern void FUN_002bd6b0(const ChallengeSettings *, s32);
extern void FUN_002bd660(s32, s32);
extern void FUN_002bfc00(void *);
extern void begin_fade_decrement(s32, s32);
extern void FUN_002a5580(void);

void FUN_002a5420(ChallengeTask *task)
{
    ChallengeSettings settings;
    ChallengeRequest request;
    ChallengeScene *scene = D_005AA604[0];
    const s32 **table = D_00455760;
    s8 *flags = settings.flags;
    ChallengeCallback callback;
    settings.mode = D_00511450[0];
    settings.first = scene->first;
    settings.secondary = scene->secondary;
    settings.second = scene->second;
    settings.option = scene->option;
    flags[0] = scene->flags[0];
    flags[1] = scene->flags[1];
    flags[2] = scene->flags[2];
    flags[3] = scene->flags[3];
    flags[4] = scene->flags[4];
    flags[5] = scene->flags[5];
    flags[6] = scene->flags[6];
    settings.scene_resource = scene->scene_resource;
    settings.queued_resource_count = table[scene->first][scene->option + D_004708D8 - 1] - scene->scene_resource;
    settings.reserved = 0;
    settings.conditions[0] = scene->conditions[0];
    settings.conditions[1] = scene->conditions[1];
    settings.conditions[2] = scene->conditions[2];
    settings.conditions[3] = scene->conditions[3];
    settings.conditions[4] = scene->conditions[4];
    settings.conditions[5] = scene->conditions[5];
    settings.conditions[6] = scene->conditions[6];
    FUN_002bd6b0(&settings, 1);
    FUN_002bd660(0x3000, 0x80000);
    request.mode = 2;
    request.enabled = 0;
    FUN_002bfc00(&request);
    begin_fade_decrement(-1, 0);
    callback = FUN_002a5580 == 0 ? (ChallengeCallback)0 : FUN_002a5580;
    task->callback = callback;
}
