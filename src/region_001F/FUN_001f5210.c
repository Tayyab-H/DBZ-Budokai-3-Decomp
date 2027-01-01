#include "common.h"
typedef struct {f32 x,y,z,w;} ScalarVec;
typedef union {u128 alignment;f32 v[4];ScalarVec fields;} Vec;
typedef struct {u32 flags;u8 pad4[0xC];Vec pos;f32 angle;s32 resource;s32 child;} Body;
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern const Vec D_0044B570,D_0044B580;
extern u8 D_00469838[];
extern s32 get_resource_header_entry(s32,s32);
extern s32 create_ordered_resource_record_with_children(s32,s32,s32);
extern u8 *register_priority_ordered_record(u32,void *,s32,void (*)(u8 *),void (*)(u8 *));
extern void *memset_001258f8(void *,s32,u32);
extern void FUN_001f1ce0(u8 *);
extern void FUN_001f1ea0(u8 *);
extern void FUN_001f1f50(u8 *);
extern void FUN_001f20a0(u8 *);
extern void normalize_vector3_in_place(void *);
extern u64 fptodp_001214f8(f32);
extern u64 MEM_Copy_0011f620(u64,u64);
extern u64 dpsub_00121988(u64,u64);
extern f32 dptofp_001220b0(u64);
extern void FUN_00209b50(s32, const void *,s32);
extern void FUN_00209950(s32, const void *,s32);
extern void build_half_angle_quaternion(void *,const void *,const void *);
static inline void cp(Vec *to,const Vec *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}
void FUN_001f5210(s32 unused,const Vec *position,const Vec *direction,s32 flags)
{
    Vec planar,basis,basis2,axis,quat;
    s32 resource=D_0051CD0C[0];
    s32 first=4,second=7,e,child;
    s32 bank;
    u8 *record;
    Body *body;
    if(flags&4){first+=0x100;second+=0x100;}
    child=0;
    bank=D_0051CD20[0]<<7;
    first+=bank;
    second+=bank;
    e=get_resource_header_entry(resource,first);
    if(e) child=create_ordered_resource_record_with_children(e,0x02000001,0);
    if(child) {
        u64 z,x;
        record=register_priority_ordered_record(0x85000000,D_00469838,0,FUN_001f1ce0,FUN_001f1ea0);
        *(u32 *)(record+0x20)&=0x8000;
        *(u32 *)(record+0x20)|=0x8000;
        memset_001258f8(record+0x30,0,0x80);
        *(s32 *)(record+0x58)=child;
        body=(Body *)(record+0x30);
        body->resource=get_resource_header_entry(D_0051CD0C[0],0x280);
        cp(&body->pos,position);
        body->pos.v[1]+=0.1f;
        planar.fields=direction->fields;
        planar.v[1]=0.0f;
        normalize_vector3_in_place(&planar);
        z=fptodp_001214f8(planar.v[2]);
        x=fptodp_001214f8(planar.v[0]);
        {
            u64 azimuth=MEM_Copy_0011f620(z,x);
            u64 half_turn=0x3FF921FB60000000ULL;
            body->angle=dptofp_001220b0(dpsub_00121988(azimuth,half_turn));
        }
        body->flags=flags&2;
    }
    e=get_resource_header_entry(resource,second);
    if(e) child=create_ordered_resource_record_with_children(e,0x02000001,0);
    else child=0;
    if(child) {
        FUN_00209b50(child,position,0);
        basis=D_0044B570;
        basis2=D_0044B580;
        cp(&axis,direction);
        {
            Vec *v=&axis;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(v)
                vsub.xyz vf1, vf0, vf1
                sqc2 vf1, 0(v)
            }
        }
        axis.v[1]=0.0f;
        normalize_vector3_in_place(&axis);
        {
            Vec *v=&axis;
            Vec *b=&basis;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(v)
                lqc2 vf2, 0(b)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(v)
            }
        }
        normalize_vector3_in_place(&axis);
        {
            Vec *q=&quat;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf0, 0(q)
            }
        }
        build_half_angle_quaternion(&quat,&basis2,&axis);
        FUN_00209950(child,&quat,0);
        record=register_priority_ordered_record(0x85000000,D_00469838,0,FUN_001f1f50,FUN_001f20a0);
        *(u32 *)(record+0x20)&=~0x800u;
        *(u32 *)(record+0x20)|=0x800;
        memset_001258f8(record+0x30,0,0x80);
        *(s32 *)(record+0x58)=child;
        body=(Body *)(record+0x30);
        body->resource=get_resource_header_entry(D_0051CD0C[0],0x280);
        body->flags=flags&2;
    }
}
