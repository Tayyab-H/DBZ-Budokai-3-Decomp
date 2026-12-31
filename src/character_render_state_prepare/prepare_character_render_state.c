#include "common.h"
typedef struct { s8 id,unused,a,b; } RenderRule;
typedef u16 InputRow[0xB8/2];
typedef struct { u8 *actor; s32 mode; s16 selector; u8 pad[2]; f32 surface_weight; } QueryContext;
extern InputRow D_00492FCC[];
extern const u8 D_003F0800[];
extern u32 advance_pseudorandom_state(s32);
extern void dispatch_character_state_action(void *,s32);
extern f32 query_collision_height(f32,f32,QueryContext *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void apply_masked_motion_matrix_offsets(void *,u32);
extern void copy_animation_state_block_to_adjacent_backup(void *);
extern void mark_character_auxiliary_resources_active(u8 *);
static inline void copy_vector(u8 *dest,u8 *source)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(dest)
    }
}
static inline void build_matrix(u8 *arg0, u8 *arg1)
{
    if (arg1 == 0)
        arg1 = arg0;
    save_vu_matrix_and_load_optional(D_003F0800);
    {
        u8 *pos = arg0 + 0x40;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(pos)
            vmulax.xyzw ACC, vf28, vf1x
            vmadday.xyzw ACC, vf29, vf1y
            vmaddaz.xyzw ACC, vf30, vf1z
            vmaddw.xyzw vf31, vf31, vf0w
        }
    }
    rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(arg0 + 0x17A4));
    /* VU0 macro code */
    asm volatile {
        sqc2 vf28, 0(arg1)
        sqc2 vf29, 0x10(arg1)
        sqc2 vf30, 0x20(arg1)
        sqc2 vf31, 0x30(arg1)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}
static inline RenderRule *find_rule(u8 *actor)
{
    s32 i;
    RenderRule *rule;
    for(i=0;i<12;i++) {
        rule=(RenderRule *)(*(u8 **)(actor+0x1CF8)+0x64+i*sizeof(RenderRule));
        if(rule->id==-1) break;
        if(rule->id==*(s32 *)(*(u8 **)(actor+0x1354)+0xB9C)) return rule;
    }
    return 0;
}
typedef struct { f32 blend; u32 mode; u32 reserved_08; u32 reserved_0c; } CharacterContactBlendParameters;
extern u8 *D_00470570;
extern s32 read_character_light_mode_entry(void *);
extern void insert_character_state_record_by_unsigned_key(u8 *,u8 *);
static inline f32 clamp_contact_response(f32 value, f32 low, f32 high)
{
    return (!(value > high)) ? ((value < low) ? low : value) : high;
}
static inline void update_contact_query(u8 *object, s32 update_response_state)
{
    QueryContext query_output;
    CharacterContactBlendParameters parameters;
    s32 animation_mode;
    f32 next_response;
    query_output.actor = object;
    query_output.selector = -1;
    query_output.mode = 0;
    *(f32 *)(object+0x1844) = query_collision_height(*(f32 *)(object+0x650), *(f32 *)(object+0x658), update_response_state ? &query_output : 0);
    if (update_response_state) {
        animation_mode = read_character_light_mode_entry(*(void **)(object+0xB7C));
        next_response = (1.0f - query_output.surface_weight) - *(f32 *)(object+0x1890);
        *(f32 *)(object+0x1890) += *(f32 *)(D_00470570+0x88F0) * (0.05f * next_response);
        *(f32 *)(object+0x1890) = clamp_contact_response(*(f32 *)(object+0x1890),0.0f,1.0f);
        if (animation_mode != 3 && animation_mode != 4) {
            parameters.blend = *(f32 *)(object+0x1890);
            parameters.mode = 0x5000;
            parameters.reserved_08 = 0;
            parameters.reserved_0c = 0;
            insert_character_state_record_by_unsigned_key(object,(u8 *)&parameters);
        }
    }
}
void prepare_character_render_state(u8 *actor)
{
    s32 selected;
    RenderRule *rule;
    rule=find_rule(actor);
    if(rule) {
        *(s16 *)(actor+0x1ABA)=rule->a;
        *(s16 *)(actor+0x1ABC)=rule->b;
    } else {
        *(s16 *)(actor+0x1ABA)=-1;
        *(s16 *)(actor+0x1ABC)=-1;
    }
    selected=*(s16 *)(actor+0x1ABA);
    if(selected<0) {
        selected=(advance_pseudorandom_state(0x20)/10u)&1u;
        if(*(s16 *)(actor+0x13A4)>-1) {
            u16 buttons=D_00492FCC[*(s16 *)(actor+0x13A4)][0];
            if(buttons&0x4000) selected=1;
            else if(buttons&0x1000) selected=0;
        }
        selected+=*(s32 *)(actor+0xBA4)*2;
    }
    *(u32 *)(actor+0x19F4)=0x3F000000;
    *(u32 *)(actor+0x19F8)=0x3F000000;
    *(s32 *)(actor+0x19FC)=0;
    *(s32 *)(actor+0x1A00)=0;
    *(s32 *)(actor+0x1A04)=0;
    *(s32 *)(actor+0x18C0)=0;
    *(u32 *)(actor+0xCA4)=0x3F800000;
    *(s32 *)(actor+0xCA8)=0;
    *(s32 *)(actor+0xB70)=selected+0x280;
    *(s16 *)(actor+0xCB6)=2;
    *(s16 *)(actor+0xCB4)=1;
    dispatch_character_state_action(actor,0xF);
    update_contact_query(actor,0);
    *(u8 *)(actor+0xCBD)=0;
    *(u8 *)(*(u8 **)(actor+0x1354)+0xCBD)=1;
    build_matrix(actor,0);
    apply_masked_motion_matrix_offsets(actor+0x650,0xffffffffu);
    copy_vector(actor+0x80,actor+0x650);
    *(f32 *)(actor+0x84)+=**(f32 **)(actor+0xB94);
    copy_vector(actor+0x60,actor+0x650);
    if(!*(s8 *)(actor+0x1FF9)) {
        *(f32 *)(actor+0x64)=*(f32 *)(actor+0x44);
        goto backup;
    }
    *(f32 *)(actor+0x64)=*(f32 *)(actor+0x44);
backup:
    copy_animation_state_block_to_adjacent_backup(actor+0x650);
    copy_vector(actor+0x50,actor+0x40);
    copy_vector(actor+0x70,actor+0x60);
    copy_vector(actor+0x90,actor+0x80);
    mark_character_auxiliary_resources_active(*(u8 **)(actor+0xB84));
}
