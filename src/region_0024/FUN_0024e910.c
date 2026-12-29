#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include "render_state_helpers.h"
#include "vector_math.h"
typedef union DrawQuad {u128 alignment; f32 v[4]; u32 bits[4];} DrawQuad;
typedef struct {u8 pad0[4]; u8 *entry; u8 pad8[0x18];} DrawFactoryRow;
typedef struct DrawFrame {
    DrawQuad near_point,far_point,colour,quaternion180,quaternion,axis,axis_scale;
    s32 mesh_index, factory_index;
    u8 *mesh, *attachment;
} DrawFrame;
typedef struct DrawRequest {
    u8 pad0[4]; s16 flags; u8 pad6[2]; u8 *actor; u8 *peer;
    u8 pad10[0x10]; DrawQuad origin, direction;
    u32 pad40; s32 callback; s32 mesh_index;
} DrawRequest;
extern void motion_float_angles_to_quaternion(f32 *,f32,f32,f32);
extern void set_global_float_quad(f32,f32,f32,f32);
extern void FUN_0013dfe0(s32);
extern void FUN_00209c50(void);
extern void FUN_00209d20(s32);
extern s32 FUN_0020ad30(s32,s32,s32);
extern s32 FUN_0020b020(s32,s32,s32);
extern void dispatch_descriptor_record_phase_callbacks(s32);
extern s32 find_motion_factory_entry(void *,void *);
extern f32 scale_angle_by_distance(const f32 *,const f32 *,f32);
extern void set_resource_translation_context(const void *,u32);
extern DrawQuad D_004502C0;
extern u8 D_0046ADE0[];
extern f32 D_0046FD80;
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 D_003F0800[];
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
#define I(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
static inline void apply_optional_colour(const u32 *colour)
{
    if (colour==0) colour=get_render_float_quad_source();
    copy_global_render_float_quad(colour);
}
static inline f32 angle_at_point(const DrawQuad *point,const f32 *view)
{
    if(view==0) return D_0046FD80;
    return scale_angle_by_distance(point->v,view,view[13]);
}
void FUN_0024e910(DrawRequest *request)
{
    DrawFrame frame;
    u8 *peer=request->peer;
    u8 *actor=request->actor;
    s32 side=I(actor,0x1350);
    if(!(request->flags&0x4000)) {
        push_vu_register_state(0);
        frame.axis_scale.v[0]=1.0f;
        frame.axis_scale.v[3]=1.0f;
        frame.axis_scale.v[1]=0.0f;
        frame.axis_scale.v[2]=0.0f;
        normalize_xyz_copy_and_return_length(frame.axis.v,request->direction.v);
        build_half_angle_quaternion(frame.quaternion.v,frame.axis_scale.v,frame.axis.v);
        motion_float_angles_to_quaternion(frame.quaternion180.v,180.0f,0.0f,0.0f);
        {f32 *product=frame.quaternion.v;
        multiply_quaternion_xyzw(product,frame.quaternion.v,frame.quaternion180.v);
        apply_quaternion_transform_to_vu_matrix(frame.quaternion.v,request->origin.v);}
        if(I(actor,0x1CFC)==0x1C) {
            DrawFactoryRow *table;
            u8 *matrix;
            u8 *resource;
            frame.colour=D_004502C0;
            table=(DrawFactoryRow *)P(P(P(P(actor,0xB88),0),0),0x14);
            frame.mesh_index=request->mesh_index;
            frame.factory_index=find_motion_factory_entry(P(P(actor,0xB88),4),D_0046ADE0);
            frame.mesh=P(P(P(actor,0xB88),4),0x14)+frame.mesh_index*80;
            frame.attachment=P(table[frame.factory_index].entry,0x18);
            D_00470238=0;
            resource=P(P(actor,0xB7C),0);
            {u8 *context=P(resource,0x5C); set_resource_translation_context(context,I(resource,0x60));}
            push_vu_register_state(0);
            {
                DrawQuad *point=&frame.near_point;
                /* VU0 macro code */
                asm volatile {sqc2 vf31,0(point)}
            }
            update_render_state_words(0x20000000,0,0,0x20000000,0);
            update_render_value_pair_a(1,0x42);
            FUN_0013dfe0((s32)frame.mesh);
            matrix=P(P(table[frame.factory_index].entry,8),0x40);
            apply_quaternion_transform_to_vu_matrix((f32 *)matrix,(f32 *)(matrix+0x10));
            {
                DrawQuad *point=&frame.far_point;
                /* VU0 macro code */
                asm volatile {sqc2 vf31,0(point)}
            }
            FUN_0013dfe0((s32)frame.attachment);
            update_render_value_pair_a(1,0x44);
            update_render_state_words(0,0x20000000,0,0,0);
            copy_vu_matrix_stack_top_or_load(0);
            D_0046FD80=angle_at_point(&frame.near_point,*(f32 **)(D_00470570+0x264));
            apply_optional_colour(frame.colour.bits);
            update_render_state_words(0x13C00720,0,0,0x10400200,0);
            FUN_0013dfe0((s32)frame.mesh);
            matrix=P(P(table[frame.factory_index].entry,8),0x40);
            apply_quaternion_transform_to_vu_matrix((f32 *)matrix,(f32 *)(matrix+0x10));
            D_0046FD80=angle_at_point(&frame.far_point,*(f32 **)(D_00470570+0x264));
            FUN_0013dfe0((s32)frame.attachment);
            set_global_float_quad(1.0f,1.0f,1.0f,1.0f);
            update_render_state_words(0,0x13C00720,0,0,0);
        }
        pop_vu_register_states(2);
        if(request->callback!=0) {
            s32 translation;
            s32 key;
            translation=FUN_0020b020(side,H(peer,0x20),H(peer,0x22));
            key=FUN_0020ad30(side,H(peer,0x20),H(peer,0x22));
            set_resource_translation_context((void *)translation,key);
            push_vu_register_state(0);
            {
                u8 *basis=D_00470570+0x60;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf28,0(basis)
                    lqc2 vf29,0x10(basis)
                    lqc2 vf30,0x20(basis)
                    lqc2 vf31,0x30(basis)
                }
            }
            {
                DrawQuad *origin=&request->origin;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1,0(origin)
                    vmulax.xyzw ACC,vf28,vf1x
                    vmadday.xyzw ACC,vf29,vf1y
                    vmaddaz.xyzw ACC,vf30,vf1z
                    vmaddw.xyzw vf31,vf31,vf0w
                }
            }
            FUN_00209d20(0);
            {
                u8 *basis=D_003F0800;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf28,0(basis)
                    lqc2 vf29,0x10(basis)
                    lqc2 vf30,0x20(basis)
                    lqc2 vf31,0x30(basis)
                }
            }
            {
                DrawQuad *origin=&request->origin;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1,0(origin)
                    vmulax.xyzw ACC,vf28,vf1x
                    vmadday.xyzw ACC,vf29,vf1y
                    vmaddaz.xyzw ACC,vf30,vf1z
                    vmaddw.xyzw vf31,vf31,vf0w
                }
            }
            dispatch_descriptor_record_phase_callbacks(request->callback);
            pop_vu_register_states(1);
            FUN_00209c50();
        }
    }
}
