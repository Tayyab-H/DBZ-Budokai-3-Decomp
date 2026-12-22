#include "m2c_prelude.h"
#include "vector_math.h"

typedef union ReactionVector {
    u128 alignment;
    f32 f[4];
} ReactionVector;

typedef struct ReactionRecord {
    u8 *peer;
    u8 *actor;
    u32 state;
    s32 index;
    s32 (*primary)(s32 *);
    void (*fallback)(void *);
} ReactionRecord;

typedef struct ReactionFrame {
    ReactionVector cross;
    ReactionVector comparison;
    ReactionVector direction;
    ReactionRecord action;
    ReactionVector movement;
} ReactionFrame;

extern u8 *D_00470570;
extern u32 D_0051CCE0[];
extern void (*D_004684A0[])(u8 *);
extern void (*D_004684B4[])(u8 *);
extern void (*D_004684E4[])(u8 *);
extern s32 FUN_001b0b10(s32 *);
extern void FUN_001b0810(void *);
extern void advance_character_frame_state_with_unit_scale(void *,s32);
extern void apply_character_animation_constraint_transform(void *,u32);
extern void update_character_contact_query_state(void *,s32);
extern s32 query_character_animation_random_probability(void *);
extern void record_character_animation_status_event(s32,void *);
extern void FUN_001d8b50(u8 *);
extern void dispatch_character_action_callback(s32,void *);
extern void clear_collision_dispatch_flag_8(void);
extern void set_character_animation_transform(u8 *);
extern s32 apply_character_health_delta(void *,s32,u32);
extern void FUN_001d8fe0(u8 *,void *);
extern void dispatch_collision_event_slot(s32,s32,void *,void *,u32);
extern void FUN_001e9b00(s32,s32,u32,void *,f32,f32);
extern void add_character_status_property_value(void *,s32,s16);

static inline s32 reaction_timer(s32 timer)
{
    if (timer == 0) return 0;
    if (timer < -5) return 0;
    if (timer > 10) return 0;
    return 1;
}

void FUN_001b87f0(u8 *actor)
{
    ReactionFrame frame;
    u8 *scene = D_00470570;
    f32 step = *(f32 *)(scene + 0x88F0) * *(f32 *)(actor + 0xC9C);
    s16 mode;
    s32 action_ready;
    s32 postpone;
    s32 scene_mode;
    f32 orientation;
    advance_character_frame_state_with_unit_scale(actor, 0);
    if (!(*(f32 *)(actor + 0xCB8) <= 0.0f)) {
        scale_vector4(step, frame.movement.f, (const f32 *)(actor + 0xD0));
        {
            ReactionVector *position = (ReactionVector *)(actor + 0x40);
            ReactionVector *movement = &frame.movement;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                lqc2 vf2, 0(movement)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(position)
            }
        }
        apply_character_animation_constraint_transform(actor, 0xFFFFFFFFu);
    }
    update_character_contact_query_state(actor, 0);
    mode = *(s16 *)(actor + 0xCB4);
    switch (mode) {
    case 0:
        if (*(s8 *)(actor + 0x1FF8) == -1 || *(s8 *)(actor + 0x2013) > 0 ||
            *(s16 *)(actor + 0xCAE) == 0x2B || *(s16 *)(actor + 0xCAE) == 0x33) {
            *(s16 *)(actor + 0xCB4) = -1;
            break;
        }
        *(s16 *)(actor + 0xCB4) = 1;
    case 1:
        if ((*(f32 *)(actor + 0x182C) - *(f32 *)(actor + 0xCB8)) < 5.0f) {
            *(s16 *)(actor + 0xCB4) = -1;
            break;
        }
        if (*(s16 *)(actor + 0x13A4) > -1) {
            action_ready = reaction_timer(*(s32 *)(actor + 0x13B0));
        } else {
            action_ready = query_character_animation_random_probability(actor);
            if (action_ready == 0)
                *(s16 *)(actor + 0xCB4) = -1;
        }
        if (action_ready != 0)
            *(s16 *)(actor + 0xCB4) = 2;
        break;
    case 2:
        if ((*(f32 *)(actor + 0x182C) - *(f32 *)(actor + 0xCB8)) < 5.0f) {
            *(s8 *)(actor + 0x1FF9) = 1;
            *(s8 *)(actor + 0x183C) = (s8)(*(s8 *)(actor + 0x183C) + 0x12);
            *(s16 *)(actor + 0xCB4) = 0;
            *(s8 *)(actor + 0x2004) = 1;
            *(s8 *)(actor + 0x1FFB) = 1;
            *(s16 *)(actor + 0xCB6) = 0;
            *(s8 *)(actor + 0x2006) = 0;
            D_004684B4[0](actor);
            record_character_animation_status_event(1, actor);
            *(s8 *)(actor + 0x183C) = (s8)(*(s8 *)(actor + 0x183C) - 0x12);
            FUN_001d8b50(actor);
            return;
        }
        break;
    default:
        break;
    }

after_mode:
    if (!(*(f32 *)(actor + 0x182C) < *(f32 *)(actor + 0xCB8)))
        return;
    scene_mode = *(s32 *)(scene + 0x88FC);
    postpone = 0;
    if (scene_mode == 3 || scene_mode == 1) {
        if (*(s32 *)(scene + 0x8900) < 0)
            postpone = 1;
    }
    if (*D_0051CCE0 != 0) {
        if (*(s8 *)(*(u8 **)(actor + 0x1354) + 0x1FF8) == -1)
            postpone = 1;
    }
    if (postpone != 0)
        FUN_001d8b50(actor);
    if (*(s8 *)(actor + 0x183F) >= 0 && *(s16 *)(scene + 0x8944) == 0) {
        s32 action_mode = *(s32 *)(scene + 0x88F8);
        if (action_mode == 4 || action_mode == 5) {
            frame.action.peer = *(u8 **)(actor + 0x1354);
            frame.action.actor = actor;
            frame.action.state = *(u32 *)(actor + 0x1840);
            frame.action.index = *(s8 *)(actor + 0x183F);
            frame.action.primary = FUN_001b0b10;
            frame.action.fallback = FUN_001b0810;
            dispatch_character_action_callback(4, &frame.action);
            if (*(s16 *)(scene + 0x8948) >= 0) {
                *(s8 *)(actor + 0x183F) = -1;
                clear_collision_dispatch_flag_8();
            }
            return;
        }
    }
    if (*(s16 *)(scene + 0x8944) != 0)
        return;
    if (*(s8 *)(actor + 0x183F) >= 0)
        return;
    *(u32 *)(actor + 0x1864) = 1;
    set_character_animation_transform(actor);
    apply_character_health_delta(actor, 100, 0x6020u);
    normalize_xyz_copy_and_return_length(frame.direction.f, (const f32 *)(actor + 0xD0));
    normalize_xyz_copy_and_return_length(frame.comparison.f, (const f32 *)(actor + 0x110));
    orientation = dot_product_xyz(frame.direction.f, frame.comparison.f);
    if (*(s8 *)(actor + 0x1FF8) <= -1 || !(orientation <= -0.7f)) {
        *(s8 *)(actor + 0x1FFB) = 1;
        *(f32 *)(actor + 0x1810) = 1.2f;
        *(f32 *)(actor + 0x1814) = 1.2f;
        *(s16 *)(actor + 0x181E) = *(s16 *)(actor + 0xCB4);
        {
            ReactionVector *cross = &frame.cross;
            ReactionVector *primary = &frame.direction;
            ReactionVector *reference = &frame.comparison;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(primary)
                lqc2 vf2, 0(reference)
                vopmula.xyz ACC, vf1, vf2
                vopmsub.xyz vf1, vf2, vf1
                sqc2 vf1, 0(cross)
            }
        }
        if (*(const s8 *)(actor + 0x183C))
            *(f32 *)(actor + 0x1814) = -*(f32 *)(actor + 0x1814);
        if (!(frame.cross.f[1] <= 0.0f))
            *(u32 *)(actor + 0x17A4) = (*(u32 *)(actor + 0x17A4) + 0x2AAAu) & 0xFFFFu;
        else
            *(u32 *)(actor + 0x17A4) = (*(u32 *)(actor + 0x17A4) - 0x2AAAu) & 0xFFFFu;
        {
            const u8 *profile = *(u8 **)(actor + 0xBB4);
            f32 offset = *(const f32 *)(profile + 0xC);
            f32 height = *(f32 *)(actor + 0x44);
            f32 surface = *(f32 *)(actor + 0x1844);
            f32 elevation;
            height += offset;
            elevation = height - surface;
            *(s8 *)(actor + 0x1FF9) = 1;
            if (elevation <= 25.0f)
                *(s8 *)(actor + 0x1FF9) = 0;
        }
        {
            ReactionVector *position = (ReactionVector *)(actor + 0x40);
            const ReactionVector *shift = (const ReactionVector *)(actor + 0x100);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                lqc2 vf2, 0(shift)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(position)
            }
        }
        {
            ReactionVector *position = (ReactionVector *)(actor + 0x40);
            const ReactionVector *old_position = (const ReactionVector *)(actor + 0x650);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                lqc2 vf2, 0(old_position)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(position)
            }
        }
        apply_character_animation_constraint_transform(actor, 0xFFFFFFFFu);
        *(s16 *)(actor + 0xCB4) = 1;
        *(s16 *)(actor + 0x181E) = (*(s8 *)(actor + 0x183C) != 0) ? 1 : 0;
        *(s8 *)(actor + 0x2004) = 1;
        *(s8 *)(actor + 0x1FFB) = 1;
        *(s16 *)(actor + 0xCB6) = 0;
        *(s8 *)(actor + 0x2006) = 0;
        D_004684A0[0](actor);
        record_character_animation_status_event(1, actor);
    } else {
        *(s16 *)(actor + 0xCB4) = (*(s8 *)(actor + 0x183C) != 0) ? 1 : 0;
        *(s8 *)(actor + 0x2004) = 1;
        *(s8 *)(actor + 0x1FFB) = 1;
        *(s16 *)(actor + 0xCB6) = 0;
        *(s8 *)(actor + 0x2006) = 0;
        D_004684E4[0](actor);
        record_character_animation_status_event(1, actor);
    }
    FUN_001d8fe0(actor, 0);
    dispatch_collision_event_slot(*(s32 *)(actor + 0x1350), 7, actor + 0x100, actor + 0x110, 0);
    FUN_001e9b00(1, 0x2D, 0, 0, 0.0f, 1.0f);
    add_character_status_property_value(actor, 0x13, 1);
}

