#include "m2c_prelude.h"
#include <stddef.h>

typedef struct CharacterInit CharacterInit;
struct CharacterInit {
    u8 pad00[0x1354];
    CharacterInit *opponent;
    u8 pad1358[0xCC8];
};

typedef struct {
    u8 pad00[0x7E0];
    s16 requested_count;
    s16 mode;
    u8 pad7E4[4];
    s16 requested_selection;
    u8 pad7EA[2];
    s32 scalar_override;
    s32 continuation;
    u8 pad7F4[4];
    s16 match_type;
    u8 pad7FA[0x36];
    CharacterInit characters[2];
    u8 pad4870[0x4068];
    s32 count;
    u8 pad88DC[0x10];
    s32 paused;
    f32 scalar;
    f32 render_scalar;
    s32 path;
    s32 state_a;
    s32 state_b;
    s32 state_c;
    u8 pad8908[0x18];
    u32 frame_a;
    u32 frame_b;
    u32 startup_mask;
    u32 view_flags;
    u32 stage_word;
    u8 pad8934[0x10];
    s16 leader_flags;
    s16 open_slot;
    s16 marker_a;
    s16 marker_b;
    u8 pad894C[0x2A];
    s8 stage_status;
    u8 pad8977[3];
    s8 override_selection;
    u8 pad897B;
    s8 feedback;
    u8 pad897D[0x12B];
    u32 event_flags;
    u8 pad8AAC;
    s8 event_enabled;
    u8 pad8AAE[3];
    s8 option_a;
    s8 option_b;
    s8 option_c;
    s8 option_d;
    s8 selection;
    s8 saved_selection;
    u8 pad8AB7[2];
    s8 selection_dirty;
    s8 upper_selection;
    s8 detail;
} SceneInit;

typedef struct {
    u8 pad00[0xC];
    s32 status;
    u8 pad10[0x4C];
} SceneInputSlot;

typedef char CharacterInitExtent[(sizeof(CharacterInit) == 0x2020) ? 1 : -1];
typedef char SceneCharactersOffset[(offsetof(SceneInit, characters) == 0x830) ? 1 : -1];
typedef char SceneRenderCountOffset[(offsetof(SceneInit, count) == 0x88D8) ? 1 : -1];
typedef char SceneEventFlagsOffset[(offsetof(SceneInit, event_flags) == 0x8AA8) ? 1 : -1];
typedef char SceneSelectionOffset[(offsetof(SceneInit, selection) == 0x8AB5) ? 1 : -1];
typedef char SceneInputStride[(sizeof(SceneInputSlot) == 0x5C) ? 1 : -1];

f32 *FUN_0021c600(void);
void set_render_feature_bit_0(s32);
void set_render_scalar_value(f32);
void initialize_shared_render_vector_state(void);

extern SceneInit *D_00470570;
extern SceneInputSlot *D_004704D4;
extern s8 D_004703F4;
extern s8 D_004B4B57[], D_004B4B58[];
extern s16 D_004E05DC[], D_004E05DE[];

void FUN_001af100(s32 resume)
{
    SceneInit *scene = D_00470570;
    CharacterInit *players = scene->characters;
    f32 *render_setting = FUN_0021c600();
    s32 requested;
    SceneInit *global_scene;
    f32 scale;
    s32 i;
    SceneInputSlot *slot;
    s32 override;

    requested = scene->requested_count;
    scene->count = requested == 0 ? 2 : requested;
    scene->requested_count = scene->count;
    if (scene->count == 2) {
        players[0].opponent = &players[1];
        players[1].opponent = players;
    }
    scene->selection = (s8)scene->requested_selection;
    scene->upper_selection = 0;

    switch (scene->mode) {
        case 0:
            if (resume == 0) {
                if (scene->continuation != -1)
                    scene->path = 0;
                else
                    scene->path = 3;
            } else {
                scene->path = 3;
            }
            scene->selection = (s8)D_004E05DC[0];
            break;
        case 1:
            if (resume == 0)
                scene->path = 1;
            else
                scene->path = 2;
            scene->selection = (s8)D_004E05DE[0];
            break;
        case 2: {
            s32 selection;
            scene->path = 2;
            scene->selection = D_004B4B57[0];
            selection = scene->selection;
            scene->selection = (s8)((selection < 2) ? selection : 2);
            scene->saved_selection = D_004B4B58[0];
            scene->upper_selection = (s8)*(const u8 *)D_004B4B57 >= 3;
            break;
        }
        case 3:
            scene->path = 4;
            scene->selection = D_00470570->override_selection;
            break;
        case 4:
            scene->path = 4;
            break;
        case 6:
            scene->path = 4;
            scene->selection = 4;
            break;
        case 5:
            if (resume == 0) {
                if (scene->continuation != -1)
                    scene->path = 0;
                else
                    scene->path = 3;
            } else {
                scene->path = 3;
            }
            scene->selection = (s8)D_004E05DC[0];
            break;
        default:
            scene->path = 1;
            scene->selection = 4;
            break;
    }
    scene->event_flags = 0;
    if (scene->match_type == 5) {
        global_scene = D_00470570;
        if (global_scene != 0) {
            s16 all_flags = -1;
            global_scene->event_flags = (u32)global_scene->event_flags & all_flags;
            global_scene->event_flags |= 0xE;
        }
    }
    scale = D_004703F4 != 3 ? 1.0f : 1.2f;
    i = 0;
    scene->render_scalar = scale;
    scene->scalar = scale;
    scene->paused = 0;
    scene->option_d = 0;
    scene->option_a = 0;
    scene->state_a = -1;
    scene->state_b = -1;
    scene->state_c = -1;
    scene->leader_flags = 0;
    scene->marker_a = -1;
    scene->marker_b = -1;
    scene->stage_status = 0;
    scene->open_slot = 0;
    slot = D_004704D4;
    do {
        if (slot->status == 0) {
            scene->open_slot = (s16)i;
            break;
        }
        ++i;
        ++slot;
    } while (i < 2);
    scene->event_enabled = 0;
    scene->option_b = 0;
    scene->option_c = -1;
    scene->view_flags = 0;
    scene->startup_mask = 0x200800;
    scene->view_flags = 0;
    scene->stage_word = 0;
    scene->selection_dirty = 0;
    scene->detail = -1;
    global_scene = D_00470570;
    global_scene->frame_a = 0;
    global_scene->frame_b = 0;
    set_render_feature_bit_0(0);
    set_render_scalar_value(scene->scalar);
    override = scene->scalar_override;
    if (override < 0)
        *render_setting = (f32)override;
    scene->feedback = 0;
    initialize_shared_render_vector_state();
}
