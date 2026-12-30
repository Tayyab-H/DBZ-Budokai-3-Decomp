#include "m2c_prelude.h"

typedef union {
    f32 component[4];
    u128 alignment;
} PositionDelta;

typedef struct CharacterRenderState CharacterRenderState;
struct CharacterRenderState {
    u8 reserved0000[0x650];
    f32 linked_position[4];
    u8 reserved0660[0x20];
    f32 position[4];
    u8 reserved0690[0x61c];
    s16 action;
    u8 reserved0CAE[0x6a6];
    CharacterRenderState *linked;
    u8 reserved1358[0x454];
    s32 animation_phase;
    u8 reserved17B0[0x20];
    f32 alternate_distance;
    f32 distance;
    u8 reserved17D8[0x30];
    f32 mode_weight;
    u8 reserved180C[0x234];
    f32 distance_gate;
    u8 reserved1A44[0x5a8];
    s16 special_mode;
    u8 reserved1FEE[0xA];
    s8 render_state;
    u8 reserved1FF9[0x16];
    s8 secondary_override;
    s8 disable_action;
    u8 reserved2011[2];
    s8 primary_override;
};

typedef struct {
    u8 reserved0000[0x7E2];
    s16 mode;
    u8 reserved07E4[0x8193];
    s8 submode;
    u8 reserved8978[0x130];
    u32 flags;
} CharacterScriptContext;

extern CharacterScriptContext *D_00470570;
extern s32 choose_character_render_callback_fallback(void *);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 passes_character_render_state_gate(void *);
extern s32 select_hyper_render_callback(void *);
extern f32 squared_length_xyz(const f32 *);

s32 select_character_render_callback_from_animation_state(void *arg)
{
    CharacterRenderState *character = arg;
    CharacterScriptContext *context;
    s32 selector;
    PositionDelta delta;
    f32 distance_squared;

    if (character->render_state <= 0)
        return 0;
    context = D_00470570;
    selector = -1;
    {
    const s32 allowed = passes_character_render_state_gate(character);
    if (character->primary_override == 1)
        return 0x29;
    if (character->secondary_override == 1)
        return 0x33;
    switch (context->mode) {
    case 3: {
        const s8 submode = D_00470570->submode;
        if (submode == 3)
            goto normal_selector;
        selector = 0;
        switch (submode) {
        case 0:
            selector = 0;
            break;
        case 1:
            selector = allowed != 0 ? 1 : selector;
            break;
        case 2:
            if (!(character->mode_weight <= 0.0f) && allowed)
                selector = 1;
            break;
        default:
            break;
        }
    return_submode:
        return selector;
    }
    case 4: {
        s32 hyper = select_hyper_render_callback(character);
        if (hyper != -3)
            selector = hyper;
        goto normal_selector;
    }
    default:
        goto normal_selector;
    }
normal_selector:
    if (selector < 0)
        selector = choose_character_render_callback_fallback(character);
    if (selector == 1) {
        if (!allowed)
            selector = 0;
        else if (is_phase_in_window_centered_at_180(character->animation_phase, 200.0f))
            selector = 3;
    }
    if (selector == 4) {
        f32 distance;
        if (character->render_state == 1)
            selector = 0;
        if (character->distance_gate <= 0.0f)
            goto alternate_distance;
        distance = character->distance;
        goto check_distance;
    alternate_distance:
        distance = character->alternate_distance;
    check_distance:
        if (!(distance < character->distance))
            selector = 0;
        if (character->disable_action)
            selector = 0;
    }

    if (selector == 0x30 || selector == 0x31) {
        s32 flags;
        CharacterScriptContext *current = D_00470570;
        if (current != 0)
            flags = current->flags & 0x800u;
        else
            flags = 0;
        if (flags || character->special_mode == 0)
            selector = 0x31;
        if (selector == 0x31) {
            CharacterScriptContext *current = D_00470570;
            if (current != 0)
                flags = current->flags & 0x400u;
            else
                flags = 0;
            if (flags)
                selector = 0;
        }
        if (character->render_state == 1)
            selector = 0;
    }

    if (is_phase_in_window_centered_at_180(character->animation_phase, 120.0f)) {
        switch (selector) {
        case 7:
            selector = 8;
            break;
        case 8:
            selector = 7;
            break;
        }
    }
    if (is_phase_in_window_centered_at_180(character->animation_phase, 145.0f) && selector != 0 && selector != 7 && selector != 8)
        selector = 0xD;

    {
        const CharacterRenderState *linked = character->linked;
        PositionDelta *vu_ptr1 = &delta;
        const f32 *vu_ptr0;
        const f32 *temp_v0 = linked->linked_position;
        vu_ptr0 = character->position;
        /* VU0 macro code */
        asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_v0)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
    }
    delta.component[1] = 0.0f;
    distance_squared = squared_length_xyz(delta.component);
    if (selector == 9) {
        s16 action = character->action;
        if (action == 5 || action == 9) {
            s16 linked_action = character->linked->action;
            if (linked_action == 6 || linked_action == 0xB || !(distance_squared < 225.0f))
                goto check_action_eleven;
        }
        selector = 5;
    }
check_action_eleven:
    if (selector == 0xB) {
        s16 action = character->action;
        if (action == 0xB)
            goto large_distance;
        if (action != 6 || !(distance_squared < 19600.0f)) {
            selector = 6;
            goto finish_selector;
        }
        goto finish_selector;
    large_distance:
        if (!(distance_squared <= 22500.0f))
            selector = 6;
    finish_selector:
        ;
    }
    return selector;
    }
}
