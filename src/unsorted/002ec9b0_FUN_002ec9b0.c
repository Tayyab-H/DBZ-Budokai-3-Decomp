#include "m2c_prelude.h"

typedef struct SceneLoadSettings {
    s8 mode, first, secondary, second;
    s8 option;
    s8 flags[7];
    u32 scene_resource;
    s32 pending_state;
    const void *resource_table;
    s32 conditions[7];
} SceneLoadSettings;

typedef struct SceneParameters {
    u8 reserved[0x11E1];
    s8 first, second, secondary;
    u8 reserved11E4[3];
    s8 option;
    s8 flags[7];
    u8 reserved11EF;
    s16 conditions[7];
    u8 reserved11FE[2];
    u32 scene_resource;
} SceneParameters;

typedef void (*SceneTaskCallback)(void *);
extern SceneParameters *volatile D_005AA604[];
extern const volatile s8 D_00511450[];
extern const u8 D_005116E0[];
extern void *D_00470960;
extern void FUN_002bfee0(s32 first, s32 second, s32 option);
extern void FUN_002bd6b0(const SceneLoadSettings *settings, s32 count);
extern void FUN_0028eb40(void *task, s32 frames, SceneTaskCallback callback, s32 flags);
extern void FUN_002ec960(void *task);

void FUN_002ec9b0(void)
{
    SceneLoadSettings settings;
    const void *resource_table = D_005116E0;
    SceneParameters *scene = D_005AA604[0];
    s8 *second = &settings.second;
    s8 *first = &settings.first;
    s8 *flags = settings.flags;

    settings.mode = D_00511450[0];
    *first = scene->first;
    settings.secondary = scene->secondary;
    *second = scene->second;
    settings.option = scene->option;
    flags[0] = scene->flags[0];
    flags[1] = scene->flags[1];
    flags[2] = scene->flags[2];
    flags[3] = scene->flags[3];
    flags[4] = scene->flags[4];
    flags[5] = scene->flags[5];
    flags[6] = scene->flags[6];
    settings.scene_resource = scene->scene_resource;
    settings.resource_table = resource_table;
    settings.pending_state = 0;
    settings.conditions[0] = scene->conditions[0];
    settings.conditions[1] = scene->conditions[1];
    settings.conditions[2] = scene->conditions[2];
    settings.conditions[3] = scene->conditions[3];
    settings.conditions[4] = scene->conditions[4];
    settings.conditions[5] = scene->conditions[5];
    settings.conditions[6] = scene->conditions[6];
    FUN_002bfee0(*first, *second, 2);
    FUN_002bd6b0(&settings, 1);
    FUN_0028eb40(D_00470960, 10, FUN_002ec960, 0);
}
