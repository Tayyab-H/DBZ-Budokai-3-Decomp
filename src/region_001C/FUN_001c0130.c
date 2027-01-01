#include "m2c_prelude.h"
#include "vector_math.h"

typedef union { u128 align; f32 v[4]; } MotionVec;

typedef struct {
    MotionVec contact, normal;
    s32 status, selected, scene_kind;
    u32 object_id;
} MotionResponse;

typedef struct { s32 indices[6]; } MotionFacingIndices;

#define F(base,n) (*(f32 *)((base)+(n)))
#define W(base,n) (*(s32 *)((base)+(n)))
#define UW(base,n) (*(u32 *)((base)+(n)))
#define H(base,n) (*(s16 *)((base)+(n)))
#define B(base,n) (*(s8 *)((base)+(n)))
#define PTR(base,n) (*(u8 **)((base)+(n)))
#define V(base,n) ((f32 *)((base)+(n)))

extern const MotionFacingIndices D_004313F0;
extern const u8 D_003F0800[];
extern u8 *D_00470570;
extern s32 D_0051CCE0[];
extern void (*D_004684A0[])(u8 *);
extern void (*D_004684B0[])(u8 *);
extern void (*D_004684B8[])(u8 *);
extern void apply_character_animation_constraint_transform(void *,u32);
extern void update_character_animation_heading(f32,void *,s32);
extern s32 is_phase_in_window_centered_at_180(s32,f32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void FUN_0013b500(s32);
extern s32 query_collision_segment_responses(MotionResponse *,const f32 *,const f32 *);
extern f32 query_collision_height(f32,f32,void *);
extern f32 MEM_CopySq_0011f680(f32,f32);
extern void record_character_animation_status_event(s32,void *);

#define MARK_TRANSITION() do { B(actor,0x2004)=1; B(actor,0x1FFB)=1; H(actor,0xCB6)=0; B(actor,0x2006)=0; } while (0)

static inline f32 planar_limit(f32 value) {if (!(0.0f <= value)) return 0.0f; return value;}
static inline f32 orient_planar_limit(f32 height,f32 limit) {if (!(height <= 0.0f)) return -limit; return limit;}
void FUN_001c0130(u8 *actor, s32 mode)
{
    MotionVec source, target, start, end;
    MotionFacingIndices remap;
    MotionVec displacement, direction;
    MotionResponse response;
    MotionVec probe;
    u8 *context;
    u8 *other;
    s32 side, hits, attempts, blocked;
    f32 slope, gain, floor_height, length;
    f32 approach;

    
    context=D_00470570;
    remap=D_004313F0;

    apply_character_animation_constraint_transform(actor,1);
    apply_character_animation_constraint_transform(PTR(actor,0x1354),1);
    update_character_animation_heading(0.000001f,actor,0);
    update_character_animation_heading(0.000001f,PTR(actor,0x1354),0);
    side = is_phase_in_window_centered_at_180(W(actor,0x17AC),180.0f);
    if (side) {
        H(actor,0xCB4) = 1;
        B(actor,0x183C) = (s8)remap.indices[B(actor,0x183C)];
    } else {
        H(actor,0xCB4) = 0;
    }
    {
        f32 *dest = source.v;
        const f32 *source = V(actor,0x650);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(source)
            sqc2 vf1,0(dest)
        }
    }
    B(actor,0x183E) = 0;

    /* Retail invocations pass only 0, 1 or 2. */
    switch (mode) {
    case 0:
        displacement.v[0] = 0.0f;
        displacement.v[1] = 0.0f;
        displacement.v[2] = F(actor,0x1828);
        displacement.v[3] = 1.0f;
        save_vu_matrix_and_load_optional(D_003F0800);
        other = PTR(actor,0x1354);
        { u16 angle=(u16)(UW(actor,0x1838)+(UW(other,0x17B0)+UW(other,0x17B8))); rotate_loaded_vu_matrix_pair_about_y(angle); }
        FUN_0013b500(W(actor,0x1834));
        {
            f32 *output_vec=displacement.v;
            const f32 *input_vec=displacement.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(input_vec)
                vmulax.xyzw acc,vf28,vf1x
                vmadday.xyzw acc,vf29,vf1y
                vmaddz.xyz vf1,vf30,vf1z
                sqc2 vf1,0(output_vec)
                vmove.xyzw vf28,vf24
                vmove.xyzw vf29,vf25
                vmove.xyzw vf30,vf26
                vmove.xyzw vf31,vf27
            }
        }
        break;
    case 2:
        displacement.v[0] = 0.0f;
        displacement.v[1] = 0.0f;
        displacement.v[2] = F(actor,0x1828);
        displacement.v[3] = 1.0f;
        save_vu_matrix_and_load_optional(D_003F0800);
        other = PTR(actor,0x1354);
        { u16 angle=(u16)(UW(other,0x17B0)+UW(actor,0x1838)); rotate_loaded_vu_matrix_pair_about_y(angle); }
        FUN_0013b500(W(actor,0x1834));
        {
            f32 *output_vec=displacement.v;
            const f32 *input_vec=displacement.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(input_vec)
                vmulax.xyzw acc,vf28,vf1x
                vmadday.xyzw acc,vf29,vf1y
                vmaddz.xyz vf1,vf30,vf1z
                sqc2 vf1,0(output_vec)
                vmove.xyzw vf28,vf24
                vmove.xyzw vf29,vf25
                vmove.xyzw vf30,vf26
                vmove.xyzw vf31,vf27
            }
        }
        break;
    case 1:
    {
        f32 *dest = displacement.v;
        const f32 *source = V(actor,0xE0);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(source)
            sqc2 vf1,0(dest)
        }
    }
        displacement.v[1] *= 0.35f;
        scale_normalize_xyz_copy_and_return_length(F(actor,0x1828),displacement.v,displacement.v);
        { f32 y=displacement.v[1];
        y=y<0.0f?-y:y;
        if(y<1.7f)displacement.v[1]=0.0f; }
        B(actor,0x183E) = 1;
        break;
    }

    {
        f32 *dest = target.v;
        const f32 *left = source.v;
        const f32 *right = displacement.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    attempts = 0;
    blocked = 0;
    response.scene_kind = 0;
retry_contact:
    ++attempts; if(attempts>4){blocked=1;goto finish_contact;}
    {
        f32 *dest = direction.v;
        const f32 *left = target.v;
        const f32 *right = source.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    normalize_vector3_in_place(direction.v);
    scale_normalize_xyz_copy_and_return_length(20.0f,probe.v,direction.v);
    {
        f32 *dest = start.v;
        const f32 *left = source.v;
        const f32 *right = probe.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    {
        f32 *dest = end.v;
        const f32 *left = target.v;
        const f32 *right = probe.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    hits = query_collision_segment_responses(&response,start.v,end.v);
    /* The native call precedes the hit-count check. */
    approach = dot_product_xyz(response.normal.v,direction.v);
    { s32 collision_enabled=1; if(H(context,0x8944)) { if(B(context,0x8AAE)==0) collision_enabled=0; } if(!collision_enabled) goto finish_contact; }
    if (hits <= 0 || !(approach < 0.0f))
        goto finish_contact;

    floor_height = query_collision_height(response.contact.v[0],response.contact.v[2],0);
    if (response.contact.v[1] < 9.0f + floor_height) {
        response.contact.v[1] = 9.0f + floor_height;
    {
        f32 *dest = displacement.v;
        const f32 *left = response.contact.v;
        const f32 *right = source.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
        scale_normalize_xyz_copy_and_return_length(F(actor,0x1828),displacement.v,displacement.v);
    {
        f32 *dest = target.v;
        const f32 *left = source.v;
        const f32 *right = displacement.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
        goto retry_contact;
    }
    slope = F(actor,0x654) - response.contact.v[1];
    {
        f32 *dest = displacement.v;
        const f32 *left = response.contact.v;
        const f32 *right = V(PTR(actor,0x1354),0x650);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    displacement.v[1] = 0.0f;
    length = length_xyz(displacement.v);
    gain = 0.6f * length - 15.0f;
    gain=planar_limit(gain);
    if ((slope < 0.0f ? -slope : slope) <= 5.0f + gain) goto blocked_contact;
    gain=orient_planar_limit(slope,gain);
    slope += gain;
    response.contact.v[1] += slope;
    {
        f32 *dest = displacement.v;
        const f32 *left = response.contact.v;
        const f32 *right = source.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    scale_normalize_xyz_copy_and_return_length(F(actor,0x1828),displacement.v,displacement.v);
    {
        f32 *dest = target.v;
        const f32 *left = source.v;
        const f32 *right = displacement.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest)
        }
    }
    goto retry_contact;

blocked_contact:
    blocked=1;
finish_contact:
    if ((response.scene_kind == 0 || D_0051CCE0[0] != 0) &&
        (B(actor,0x1FF8) == -1 || B(PTR(actor,0x1354),0x1FF8) == -1 || B(actor,0x2013) == 1)) {
        f32 heading;
        normalize_vector3_in_place(direction.v);
        H(actor,0x181E) = H(actor,0xCB4);
        H(actor,0xCB4) = 1;
        F(actor,0x1814) = 0.03f * F(actor,0x1828);
        F(actor,0x1810) = 3.0f * direction.v[1];
        heading = MEM_CopySq_0011f680(direction.v[0],direction.v[2]);
        if (side)
            F(actor,0x1814) = -F(actor,0x1814);
        MARK_TRANSITION();
        D_004684A0[0](actor);
        record_character_animation_status_event(1,actor);
        if (side)
            heading += 3.1415927f;
        W(actor,0x17A4) = (s32)(((u32)(s32)(65536.0f * (heading / 6.2831855f)) + 0x8000u) & 0xFFFFu);
    } else if (blocked != 0) {
        scale_normalize_xyz_copy_and_return_length(3.0f,V(actor,0xD0),direction.v);
    {
        f32 *dest = V(actor,0x100);
        const f32 *source = response.contact.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(source)
            sqc2 vf1,0(dest)
        }
    }
    {
        f32 *dest = V(actor,0x110);
        const f32 *source = response.normal.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(source)
            sqc2 vf1,0(dest)
        }
    }
        B(actor,0x183C)=(s8)H(actor,0xCB4);
        MARK_TRANSITION();
        D_004684B8[0](actor);
        record_character_animation_status_event(1,actor);
        if (B(PTR(actor,0x1354),0x183F) < 0 &&
            (response.status == 2 || response.status == 3) && !(H(context,0x7EA) & 2)) {
            s32 slot = 0;
            B(actor,0x183F) = (s8)response.selected;
            W(actor,0x1840) = response.scene_kind;
            UW(actor,0x1A6C) = response.object_id;
            UW(PTR(actor,0x1354),0x1A6C) = response.object_id;
            for(;slot<W(context,0x88D8);++slot) {
                if(W(actor,0x1350)!=slot) {
                    u32 offset=(u32)slot*0x2020;u8 *entry=(u8 *)(offset+(u32)context);
                    if(B(entry,0x2828)!=-1)B(entry,0x2828)=0;
                }
            }
        } else {
            B(actor,0x183F) = -1;
            W(actor,0x1840) = 0;
            UW(actor,0x1A6C) = 0;
            UW(PTR(actor,0x1354),0x1A6C) = 0;
        }
    } else {
        scale_normalize_xyz_copy_and_return_length(3.0f,V(actor,0xD0),direction.v);
        MARK_TRANSITION();
        D_004684B0[0](actor);
        record_character_animation_status_event(1,actor);
    }
}




