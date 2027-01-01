#include "m2c_prelude.h"
#include <stddef.h>
typedef union Vector {u128 alignment;f32 lanes[4];} Vector;
typedef struct {Vector unit,reference,quaternion,offset;} Workspace;
typedef struct {f32 timer;s16 flags,amount;u8 *owner,*params;Vector anchor,position,velocity,delta;u32 goal;u32 reserved;void *first,*second;} Effect;
typedef struct {Vector center;u8 pad10[0x24];s16 amount;} Cursor;
typedef struct {u8 header[0x10];Cursor cursor;u8 rest[0x480-0x10-sizeof(Cursor)];} Bank;
typedef char check[(offsetof(Effect,anchor)==0x10&&offsetof(Effect,goal)==0x50&&offsetof(Effect,first)==0x58&&sizeof(Bank)==0x480&&offsetof(Cursor,amount)==0x34)?1:-1];
extern Bank *D_0046FE4C;
extern u8 *D_0046FE54,*D_00470570;
extern s8 D_004703F4;
extern void FUN_0020d400(Vector *,const void *,u32);
extern void FUN_002499a0(u8 *,const Vector *,u8 *,u8 *,f32);
extern f32 normalize_vector3_in_place(f32 *);
extern f32 normalize_xyz_copy_and_return_length(f32 *,const f32 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,const f32 *);
extern void scale_vector4(f32,f32 *,const f32 *);
extern void *FUN_0020b020(s32,s32,s32);
extern void *create_ordered_resource_record_with_children(void *,u32,s32);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern void FUN_00209850(void *,const void *);
void FUN_0024e1a0(Effect *effect)
{
    u8 *params=effect->params;
    u8 *owner=effect->owner;
    Bank *bank=D_0046FE4C;
    u8 *shared=D_0046FE54;
    s32 side=*(s32 *)(owner+0x1350);
    Cursor *cursor;
    Workspace work;
    f32 step;
    void *root;
    u32 flags;
    flags=(u32)side<<3;
    flags+=(u32)side;
    { Bank *row=(Bank *)((u8 *)bank+(flags<<7)); cursor=&row->cursor; }
    effect->goal = *((u32 *) (0x10 + shared));
    if (0x100 & (*((s16 *) (0x60 + D_0046FE54)))) {
        FUN_0020d400(&effect->anchor,owner,*(u32 *)(params+0x2C));
        {
            Vector *destination=&cursor->center;
            Vector *source=&effect->anchor;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(source)
                sqc2 vf1,0(destination)
            }
        }
        {
            Vector *out=&effect->velocity;
            Vector *right=&effect->anchor;
            Vector *left=(Vector *)(*(u8 **)(owner+0x1354)+0x740);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(left)
                lqc2 vf2,0(right)
                vsub.xyz vf1,vf1,vf2
                sqc2 vf1,0(out)
            }
        }
        normalize_vector3_in_place(effect->velocity.lanes);
        cursor->amount=effect->amount;
    } else {
        FUN_0020d400(&effect->anchor,owner,*(u32 *)(params+0x2C));
        FUN_002499a0((u8 *)&effect->velocity,&effect->anchor,owner,params,30.0f);
    }
    {
        Vector *dst=&effect->position;
        Vector *src=&effect->anchor;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(src)
            sqc2 vf1,0(dst)
        }
    }
    if(D_00470570)step=*(f32 *)(D_00470570+0x88F0);
    else if(D_004703F4!=3)step=1.0f;else step=1.2f;
    scale_vector4(*(f32 *)(params+0x28)*step,effect->velocity.lanes,effect->velocity.lanes);
    {
        Vector *out=&effect->delta;
        Vector *left=(Vector *)(owner+0x8A0);
        Vector *right=&effect->anchor;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(left)
            lqc2 vf2,0(right)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
        }
    }
    { f32 *direction=effect->velocity.lanes;
      f32 distance=*(f32 *)(params+0x1C);
      scale_normalize_xyz_copy_and_return_length(distance,work.offset.lanes,direction); }
    {
        Vector *dst=&effect->anchor;
        Vector *src=&work.offset;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(dst)
            lqc2 vf2,0(src)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dst)
        }
    }
    {
        Vector *dst=&effect->position;
        Vector *src=&work.offset;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(dst)
            lqc2 vf2,0(src)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dst)
        }
    }
    root=FUN_0020b020(side,*(s16 *)(params+0x30),*(s16 *)(params+0x36));
    if(side)flags=0x04000020;else flags=0x04000010;
    effect->first=create_ordered_resource_record_with_children(root,flags,0);
    root=FUN_0020b020(side,*(s16 *)(params+0x58),*(s16 *)(params+0x5E));
    if(side)flags=0x04000020;else flags=0x04000010;
    effect->second=create_ordered_resource_record_with_children(root,flags,0);
    work.reference.lanes[1]=1.0f;
    work.reference.lanes[3]=1.0f;
    work.reference.lanes[0]=0.0f;
    work.reference.lanes[2]=0.0f;
    normalize_xyz_copy_and_return_length(work.unit.lanes,effect->velocity.lanes);
    {
        Vector *v=&work.unit;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(v)
            vsub.xyz vf1,vf0,vf1
            sqc2 vf1,0(v)
        }
    }
    build_half_angle_quaternion(work.quaternion.lanes,work.reference.lanes,work.unit.lanes);
    FUN_00209850(effect->first,&work.quaternion);
    FUN_00209850(effect->second,&work.quaternion);
}
