#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include "character_animation_action_abi.h"

typedef union EncounterVector {
    u128 aligned;
    f32 f[4];
} EncounterVector;

typedef struct EncounterTrace {
    EncounterVector point;
    EncounterVector normal;
    u32 face, owner, material, detail;
} EncounterTrace;

typedef struct EncounterRequest {
    u8 opaque_00[0x0C];
    s32 kind;
    u32 actor_index;
    u8 opaque_14[0x18];
} EncounterRequest;

typedef union EncounterHeadings {
    struct {
        u128 first_four;
        u64 next_two;
        f32 final_heading;
    } parts;
    f32 headings[7];
} EncounterHeadings;

typedef struct EncounterFrame {
    EncounterVector side_test;
    EncounterTrace result;
    EncounterHeadings search;
    EncounterVector displacement;
    EncounterVector direction;
    EncounterVector end;
    EncounterVector origin;
    EncounterRequest request;
} EncounterFrame;

extern const u8 D_003F0800[];
extern const EncounterHeadings D_00431420[];
extern const EncounterVector D_00431440[];
extern void FUN_001b05e0(s32, f32, f32);
extern void FUN_001abd30(void *);
extern void FUN_00218440(s32, const void *);
extern s32 is_special_character_motion_variant(const void *);
extern void set_character_animation_transform(u8 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);
extern void rotate_vu_matrix_xz_basis(f32);
extern s32 query_collision_segment_responses(EncounterTrace *,const EncounterVector *,const EncounterVector *);
extern void update_character_contact_query_state(void *,s32);
extern void apply_character_animation_constraint_transform(void *,u32);
extern void snapshot_character_animation_cached_state(void *);
extern void reset_character_animation_action_state(void *);
extern void update_character_animation_heading(f32,void *,s32);
extern s32 lookup_character_animation_transition_rule(u8 *,s32);
extern void reset_character_animation_request_state(void *);
extern void release_character_animation_rpc_state_if_active(u8 *);
extern void add_character_status_property_value(void *,s32,s16);
extern void set_character_status_property_value_if_valid(void *,s32,u16);

static inline f32 encounter_radians(f32 bearing)
{
    return (3.1415927f * (2.0f * bearing)) / 360.0f;
}

void FUN_001b46c0(u8 *actor)
{
    EncounterFrame f;
    s32 flip = 0;
    s32 trigger;
    *(s16 *)(actor + 0xCAE) = *(s16 *)(actor + 0xCAC);
    *(s16 *)(actor + 0xCAC) = 0x27;
    if (*(s16 *)(actor + 0xCAE) == *(s16 *)(actor + 0xCAC))
        *(s16 *)(actor + 0xCB0) = (s16)(*(s16 *)(actor + 0xCB0) + 1);
    else
        *(s16 *)(actor + 0xCB0) = 0;
    trigger = -1;
    if (trigger == -1)
        trigger = *(s16 *)(actor + 0xCAC);
    switch (trigger) {
    case 0: *(u16 *)(actor + 0xCB2) = 1; break;
    case 1: *(u16 *)(actor + 0xCB2) = 2; break;
    case 4: *(u16 *)(actor + 0xCB2) = 4; break;
    case 5: *(u16 *)(actor + 0xCB2) = 8; break;
    case 6: *(u16 *)(actor + 0xCB2) = 0x10; break;
    case 7: case 8: *(u16 *)(actor + 0xCB2) = 0x20; break;
    case 9: *(u16 *)(actor + 0xCB2) = 0x40; break;
    case 11: *(u16 *)(actor + 0xCB2) = 0x80; break;
    default: *(u16 *)(actor + 0xCB2) = 0; break;
    }
    if (*(s8 *)(actor + 0x2010) != 0)
        *(u16 *)(actor + 0xCB2) |= 0x8000u;
    if (*(s8 *)(actor + 0x2011) != 0)
        *(u16 *)(actor + 0xCB2) |= 0x4000u;
    *(s16 *)(actor + 0xCB4) = (s16)is_special_character_motion_variant(actor);
    if (*(s16 *)(actor + 0xCB4) == 0) {
        s32 heading;
        s32 attempt;
        f.request.actor_index = *(u32 *)(actor + 0x1350);
        f.request.kind = 0;
        FUN_00218440(0xE, &f.request);
        *(u32 *)(actor + 0x1864) = 1;
        set_character_animation_transform(actor);
        {
            const u8 *peer = *(const u8 **)(actor + 0x1354);
            EncounterVector *direction = &f.direction;
            const EncounterVector *p = (const EncounterVector *)(actor + 0x650);
            const EncounterVector *q = (const EncounterVector *)(peer + 0x650);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(q)
                lqc2 vf2, 0(p)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(direction)
            }
        }
        f.direction.f[1] = 0.0f;
        {
            const u8 *peer = *(const u8 **)(actor + 0x1354);
            const u8 *peer_profile = *(const u8 **)(peer + 0xBB4);
            const u8 *own_profile = *(const u8 **)(actor + 0xBB4);
            f32 peer_radius = *(const f32 *)(peer_profile + 0x10);
            f32 own_radius = *(const f32 *)(own_profile + 0x10);
            scale_normalize_xyz_copy_and_return_length(own_radius + peer_radius,f.direction.f,f.direction.f);
        }
        {
            EncounterVector *origin;
            const EncounterHeadings *src;
            EncounterHeadings *dst;
            const EncounterVector *peer_pos;
            u128 first;
            u64 next;
            f32 final;
            src = D_00431420;
            dst = &f.search;
            heading = 0;
            first = src->parts.first_four;
            next = src->parts.next_two;
            final = src->parts.final_heading;
            dst->parts.first_four = first;
            dst->parts.next_two = next;
            dst->parts.final_heading = final;
            origin = &f.origin;
            peer_pos = (const EncounterVector *)(*(u8 **)(actor + 0x1354) + 0x650);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(peer_pos)
                sqc2 vf1, 0(origin)
            }
        }
        attempt = 0;
        f.origin.f[1] = *(f32 *)(actor + 0x654);
        goto test_headings;
headings:
        save_vu_matrix_and_load_optional(D_003F0800);
        rotate_vu_matrix_xz_basis(encounter_radians(f.search.headings[(u32)heading]));
        {
            EncounterVector *to = &f.displacement;
            EncounterVector *from = &f.direction;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(from)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(to)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
        {
            EncounterVector *end = &f.end;
            EncounterVector *origin = &f.origin;
            EncounterVector *displacement = &f.displacement;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(origin)
                lqc2 vf2, 0(displacement)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(end)
            }
        }
        {
            const EncounterVector *start = &f.origin;
            const EncounterVector *end = &f.end;
            EncounterTrace *result = &f.result;
            if (query_collision_segment_responses(result, start, end) == 0)
                goto found_heading;
        }
        ++attempt;
        ++heading;
test_headings:
        if (attempt < 7)
            goto headings;
found_heading:
        if (heading < 7) {
            *(s8 *)(actor + 0x1FF9) = *(s8 *)(*(u8 **)(actor + 0x1354) + 0x1FF9);
            {
                EncounterVector *position = (EncounterVector *)(actor + 0x40);
                const EncounterVector *peer_pos = (const EncounterVector *)(*(u8 **)(actor + 0x1354) + 0x650);
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(peer_pos)
                    sqc2 vf1, 0(position)
                }
            }
            {
                EncounterVector *position = (EncounterVector *)(actor + 0x40);
                EncounterVector *displacement = &f.displacement;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(position)
                    lqc2 vf2, 0(displacement)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(position)
                }
            }
            update_character_contact_query_state(actor, 0);
            if (*(s8 *)(actor + 0x1FF9) == 0) {
                *(u32 *)(actor + 0x1864) = 8;
                set_character_animation_transform(actor);
            }
        }
        apply_character_animation_constraint_transform(actor, 0xFFFFFFFFu);
        snapshot_character_animation_cached_state(actor);
    } else {
        *(u32 *)(actor + 0x1864) = 1;
        set_character_animation_transform(actor);
        f.side_test = D_00431440[0];
        push_vu_register_state(actor);
        invert_affine_matrix_or_current_vu_transform(0);
        {
            EncounterVector *to = &f.side_test;
            EncounterVector *from = &f.side_test;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(from)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddaz.xyzw ACC, vf30, vf1z
                vmaddw.xyzw vf1, vf31, vf0w
                sqc2 vf1, 0(to)
            }
        }
        pop_vu_register_states(1);
        if (f.side_test.f[0] < 0.0f)
            flip = 1;
    }

    *(u32 *)(actor + 0xB70) = (u32)flip + 0xEC;
    if (*(s8 *)(actor + 0x1FF9) != 0)
        *(u32 *)(actor + 0xB70) += 0x100u;
    reset_character_animation_action_state(actor);
    *(f32 *)(actor + 0xCA4) = 1.0f;
    *(f32 *)(actor + 0xCA8) = 0.0f;
    update_character_animation_heading(1.0f, actor, 0);
    *(u32 *)(actor + 0xCB8) = 0;
    *(s8 *)(actor + 0x2003) = 0;
    *(s8 *)(actor + 0x1FFD) = 0;
    *(s16 *)(actor + 0x181C) = 0;
    *(s16 *)(actor + 0xCB6) = 0;
    {
        s8 standard;
        if (*(s16 *)(actor + 0xCB4) != 0)
            standard = 0;
        else
            standard = 1;
        *(s8 *)(actor + 0xCBD) = (s8)standard;
    }
    *(s8 *)(actor + 0x2004) = (*(s16 *)(actor + 0xCB4) != 0) ? 1 : 0;
    if (lookup_character_animation_transition_rule(actor, *(s32 *)(actor + 0xBA4)) == 1)
        *(f32 *)(actor + 0x1A44) *= 1.25f;
    reset_character_animation_request_state(actor);
    release_character_animation_rpc_state_if_active(actor);
    FUN_001b05e0(0, 0.8f, 0.08f);
    FUN_001abd30(actor + 0x1360);
    *(s8 *)(*(u8 **)(actor + 0x1354) + 0x200C) = 1;
    FUN_001dd680(actor, 0);
    add_character_status_property_value(actor, 9, 1);
    set_character_status_property_value_if_valid(actor, 31, 0);
}

