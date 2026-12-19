#include "m2c_prelude.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    s32 transition_tick;
    u8 pad_04[8];
    s32 choice_count;
} MainMenuTaskSelection;
typedef struct {
    u8 pad_00[0x1C];
    uintptr_t callback_address;
    u8 pad_20[0x10];
    MainMenuTaskSelection selection;
} MainMenuTask;

typedef struct {
    s32 command_210;
    u8 pad_214[4];
    s32 tick_218;
    u8 pad_21C[4];
    s32 option_commands[3];
    s32 option_ticks[3];
    s32 command_238;
} MainMenuOptionPanel;

typedef struct {
    u8 pad_000[0x50];
    s32 profile_mode;
    s32 selected;
    u8 pad_058[4];
    u8 direct_profile;
    u8 pad_05D[0x33];
    s32 command_090;
    u8 pad_094[4];
    s32 tick_098;
    u8 pad_09C[0x24];
    s32 command_0C0;
    u8 pad_0C4[4];
    s32 tick_0C8;
    u8 pad_0CC[0x24];
    s32 command_0F0;
    u8 pad_0F4[4];
    s32 tick_0F8;
    u8 pad_0FC[4];
    s32 command_100;
    u8 pad_104[0x1C];
    s32 command_120;
    u8 pad_124[4];
    s32 tick_128;
    u8 pad_12C[0x30];
    s32 flag_15C;
    u8 pad_160[0x28];
    s32 track_tick;
    u8 pad_18C[4];
    s32 track_logo;
    u8 pad_194[0x1C];
    s32 command_1B0;
    u8 pad_1B4[4];
    s32 tick_1B8;
    u8 pad_1BC[4];
    s32 track_state;
    u8 pad_1C4[0x4C];
    MainMenuOptionPanel options;
    u8 pad_23C[4];
    s32 flag_240;
    u8 pad_244[4];
    s32 tick_248;
    u8 pad_24C[4];
    s32 flag_250;
    u8 pad_254[0x1C];
    u8 *active_profile;
    u8 pad_274[0xC];
} MainMenuScene;

#define LAYOUT(name, type, field, offset) typedef char name[(offsetof(type, field) == (offset)) ? 1 : -1]
LAYOUT(TaskCallbackOffset, MainMenuTask, callback_address, 0x1C);
LAYOUT(TaskTransitionOffset, MainMenuTask, selection, 0x30);
LAYOUT(TaskChoiceCountOffset, MainMenuTaskSelection, choice_count, 0xC);
LAYOUT(SceneChoiceOffset, MainMenuScene, selected, 0x54);
LAYOUT(SceneOptionsOffset, MainMenuScene, options, 0x210);
LAYOUT(SceneOptionCommandsOffset, MainMenuOptionPanel, option_commands, 0x10);
LAYOUT(SceneOptionTicksOffset, MainMenuOptionPanel, option_ticks, 0x1C);
LAYOUT(SceneProfileOffset, MainMenuScene, active_profile, 0x270);
typedef char MainMenuSceneAllocation[(sizeof(MainMenuScene) == 0x280) ? 1 : -1];
#undef LAYOUT

extern u8 *D_004707E0;
#define MENU_STATE ((MainMenuScene *)D_004707E0)
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[];
extern u16 D_00493086[], D_0049308A[], D_004930EA[];
extern f32 D_004E0614[], D_004E0618[];
extern u32 D_00452EE4[], D_00452EE8[], D_00452EEC[];
extern const char D_0046B440[];
extern u8 D_0058F680[];
typedef struct { u8 bytes[8]; } MenuSystemClock;
extern MenuSystemClock D_00470840;

s32 FUN_00143f20(s32, s32, f32);
s32 FUN_00143d60(s32, s32, s32, s32 *);
void FUN_001ef880(void *, void *);
void FUN_001ef730(u8 *);
void FUN_001f0790(void);
void FUN_00269b90(void);
void FUN_00269cc0(void);
void FUN_0026f170(s32);
void FUN_00276b50(s32);
void FUN_00272c30(s32);
void FUN_002e3f60(s32, s32, s32);
s32 FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
void FUN_002b5fd0(s64, s32);
u8 *allocate_pool_block(s32, u32, const char *, s32);
void *memcpy_00125740(void *, const void *, s32);
void set_audio_route_state(s32, char);
void set_audio_route_gain(s32, f32);
s32 request_audio_resource_on_route(s32, u32, s32);

void FUN_0026a4f0(void *);
void FUN_0026adc0(void *);
void FUN_0026b010(void *);
void FUN_0026b250(void *);
void FUN_0026b460(u8 *);

static inline void reset_selection_panels(void)
{
    MainMenuScene *scene;
    scene = MENU_STATE;
    scene->command_090 = 3;
    scene->tick_098 = 0;
    scene = MENU_STATE;
    scene->command_0C0 = 0xD;
    scene->tick_0C8 = 0;
    scene = MENU_STATE;
    scene->command_0F0 = 0x43;
    scene->command_100 = 0x44;
    scene->tick_0F8 = 0;
    scene = MENU_STATE;
    scene->options.command_210 = 0x3A;
    scene->options.command_238 = 0x3B;
    scene->options.tick_218 = 0;
    scene = MENU_STATE;
    scene->command_120 = 0xE;
    scene->tick_128 = 0;
    MENU_STATE->flag_15C = 1;
    scene = MENU_STATE;
    scene->command_1B0 = 0xF;
    scene->tick_1B8 = 0;
    MENU_STATE->track_state = -1;
    scene = MENU_STATE;
    scene->track_logo = -1;
    scene->track_tick = 0;
    scene = MENU_STATE;
    scene->flag_240 = 1;
    scene->tick_248 = 0;
    scene->flag_250 = 0;
}

static inline void play_menu_feedback(s32 sound)
{
    FUN_00143f20(0, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f))
        FUN_00143d60(0, 0, sound, 0);
}

/* The three stock step installers set choice_count=3; the menu's
 * zero-initialized selection is retained modulo that count. */
void FUN_0026a680(u8 *task_bytes)
{
    MainMenuTask *task = (MainMenuTask *)task_bytes;
    MainMenuTaskSelection *selection_task;
    MainMenuScene *scene;
    u32 navigation, action;
    u16 left_first;
    u32 left_navigation, right_navigation;
    s32 selected;
    selection_task = &task->selection;
    left_first = D_00492FD2[0];
    left_navigation = left_first | D_00493032[0];
    right_navigation = D_0049308A[0] | D_004930EA[0];
    navigation = left_navigation | right_navigation;
    action = D_00492FCE[0] | D_00493086[0];
    selected = MENU_STATE->selected;

    FUN_00269b90();
    FUN_00269cc0();

    if (action & 0x1000) {
        play_menu_feedback(5);
        set_audio_route_state(1, 1);
        scene = MENU_STATE;
        if (scene->direct_profile != 0) {
            const char *source_file = D_0046B440;
            u8 *profile = allocate_pool_block(0xD680, 0, source_file, 0xAD5);
            memcpy_00125740(profile, D_0058F680 + MENU_STATE->profile_mode * 0xD680, 0xD680);
            FUN_001ef880(profile, &D_00470840);
            FUN_001ef730(profile);
            FUN_001f0790();
            FUN_002e3f60(4, MENU_STATE->profile_mode, (s32)(uintptr_t)profile);
            MENU_STATE->active_profile = profile;
            task->callback_address = FUN_0026a4f0 == 0 ? 0 : (uintptr_t)FUN_0026a4f0;
            return;
        }
        scene->options.command_210 = 0x3C;
        scene->options.tick_218 = 0;
        scene = MENU_STATE;
        scene->command_0F0 = 0x45;
        scene->tick_0F8 = 0;
        scene = MENU_STATE;
        scene->flag_240 = 1;
        scene->tick_248 = 0;
        scene->flag_250 = 0;
        MENU_STATE->track_state = -1;
        scene = MENU_STATE;
        scene->track_logo = -1;
        scene->track_tick = 0;
        task->callback_address = FUN_0026b460 == 0 ? 0 : (uintptr_t)FUN_0026b460;
        FUN_0028dfc0(6, 0, MENU_STATE->profile_mode, 0, 0, 0, 0, 0, 0x1F);
        return;
    }

    if (action & 0x4000) {
        play_menu_feedback(3);
        switch (selected) {
        case 0:
            set_audio_route_state(1, 1);
            FUN_0026f170(MENU_STATE->profile_mode);
            reset_selection_panels();
            task->callback_address = FUN_0026b250 == 0 ? 0 : (uintptr_t)FUN_0026b250;
            break;
        case 1:
            set_audio_route_state(1, 1);
            FUN_00276b50(MENU_STATE->profile_mode);
            reset_selection_panels();
            task->callback_address = FUN_0026b010 == 0 ? 0 : (uintptr_t)FUN_0026b010;
            break;
        case 2:
            set_audio_route_state(1, 1);
            MENU_STATE->track_state = -1;
            scene = MENU_STATE;
            scene->track_logo = -1;
            scene->track_tick = 0;
            FUN_00272c30(MENU_STATE->profile_mode);
            selection_task->transition_tick = 0;
            task->callback_address = FUN_0026adc0 == 0 ? 0 : (uintptr_t)FUN_0026adc0;
            break;
        }
    }

    if (action & 1U) {
        play_menu_feedback(3);
        FUN_002b5fd0(0x0080004000040000LL, 3);
        navigation = 0;
    }

    switch (navigation & 0xF0U) {
    case 0x10:
        selected = (selected + selection_task->choice_count - 1) % selection_task->choice_count;
        play_menu_feedback(2);
        break;
    case 0x40:
        selected = (selected + selection_task->choice_count + 1) % selection_task->choice_count;
        play_menu_feedback(2);
        break;
    }

    scene = MENU_STATE;
    if (scene->selected != selected) {
        MainMenuOptionPanel *options = &scene->options;
        s32 next_option_command = 0x39;
        options->option_commands[scene->selected] = 0x38;
        options->option_ticks[MENU_STATE->selected] = 0;
        options->option_commands[selected] = next_option_command;
        options->option_ticks[selected] = 0;
        switch (selected) {
        case 0: {
            u32 resource;
            MENU_STATE->track_state = 9;
            scene = MENU_STATE;
            scene->track_logo = 9;
            scene->track_tick = 0;
            resource = D_00452EE4[0];
            set_audio_route_gain(1, D_004E0618[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        }
        case 1: {
            u32 resource;
            MENU_STATE->track_state = 10;
            scene = MENU_STATE;
            scene->track_logo = 10;
            scene->track_tick = 0;
            resource = D_00452EE8[0];
            set_audio_route_gain(1, D_004E0618[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        }
        case 2: {
            u32 resource;
            MENU_STATE->track_state = 11;
            scene = MENU_STATE;
            scene->track_logo = 11;
            scene->track_tick = 0;
            resource = D_00452EEC[0];
            set_audio_route_gain(1, D_004E0618[0]);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        }
        }
    }
    MENU_STATE->selected = selected;
}
