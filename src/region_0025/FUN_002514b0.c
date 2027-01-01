#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "vector_math.h"
typedef union EffectVector { u128 alignment; f32 lanes[4]; } EffectVector;
typedef struct QuaternionWorkspace {
    EffectVector unit,reference,quaternion,offset,second_anchor;
} QuaternionWorkspace;
typedef struct EffectSetup {
    f32 timer; s16 flags,duration; u8 *owner,*params;
    EffectVector anchor,position,velocity;
    u32 goal_word,reserved44;
    OrderedResourceRecord *first_resource,*second_resource;
} EffectSetup;
extern u8 *D_0046FE54;
extern u8 *D_0046FE4C;
extern u8 *D_00470570;
extern s8 D_004703F4;
extern void FUN_0020d400(EffectVector *,const void *,u32);
extern void FUN_002499a0(u8 *,const EffectVector *,u8 *,u8 *,f32);
extern OrderedResourceDescriptorRoot *FUN_0020b020(s32,s32,s32);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern void FUN_00209850(void *,s32);
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
#define I(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
static inline s32 scene_mode(void)
{
    if(D_00470570) return H(D_00470570,0x8944);
    return 0;
}
void FUN_002514b0(EffectSetup *effect)
{
    QuaternionWorkspace work;
    u8 *params=effect->params;
    u8 *owner=effect->owner;
    u8 *bank_base=D_0046FE4C;
    s32 side=I(owner,0x1350);
    u8 *bank;
    f32 multiplier;
    OrderedResourceDescriptorRoot *root;
    u32 resource_flags;
    s16 selector;
    EffectVector *position;
    {resource_flags=(u32)side<<3; resource_flags+=(u32)side; effect->goal_word=I(D_0046FE54,0x10); bank=bank_base+(resource_flags<<7)+0x10;}
    if(H(D_0046FE54,0x60)&0x100) {
        FUN_0020d400(&effect->anchor,owner,I(params,0x2C));
        {
            EffectVector *src=&effect->anchor;
            EffectVector *dst=(EffectVector *)bank;
            /* VU0 macro code */
            asm volatile {lqc2 vf1,0(src)
                          sqc2 vf1,0(dst)}
        }
        {
            EffectVector *velocity=&effect->velocity;
            EffectVector *anchor=&effect->anchor;
            EffectVector *peer_pos=(EffectVector *)(P(owner,0x1354)+0x740);
            /* VU0 macro code */
            asm volatile {lqc2 vf1,0(peer_pos)
                          lqc2 vf2,0(anchor)
                          vsub.xyz vf1,vf1,vf2
                          sqc2 vf1,0(velocity)}
        }
        normalize_vector3_in_place(effect->velocity.lanes);
        H(bank,0x34)=effect->duration;
    } else {
        if(scene_mode()!=0) {
            selector=H(params,0xE0);
            if(selector==2) {
                u8 *peer=P(owner,0x1354);
                u32 joint=I(params,0x2C);
                FUN_0020d400(&effect->anchor,peer,joint);
                FUN_002499a0((u8 *)&effect->velocity,&effect->anchor,P(owner,0x1354),params,30.0f);
            } else if(selector==3) {
                EffectVector *velocity;
                FUN_0020d400(&effect->anchor,owner,I(params,0x2C));
                FUN_0020d400(&work.second_anchor,owner,I(params,0xE8));
                velocity=&effect->velocity;
                {
                    EffectVector *second=&work.second_anchor;
                    EffectVector *anchor=&effect->anchor;
                    /* VU0 macro code */
                    asm volatile {lqc2 vf1,0(second)
                                  lqc2 vf2,0(anchor)
                                  vsub.xyz vf1,vf1,vf2
                                  sqc2 vf1,0(velocity)}
                }
                normalize_vector3_in_place((&effect->velocity)->lanes);
            } else if(selector==4) {
                EffectVector *velocity,*anchor,*second;
                FUN_0020d400(&effect->anchor,owner,I(params,0x2C));
                FUN_0020d400(&work.second_anchor,owner,I(params,0xE8));
                anchor=&effect->anchor;
                second=&work.second_anchor;
                {

                    velocity=&effect->velocity;
                    /* VU0 macro code */
                    asm volatile {lqc2 vf1,0(anchor)
                                  lqc2 vf2,0(second)
                                  vsub.xyz vf1,vf1,vf2
                                  sqc2 vf1,0(velocity)}
                }
                normalize_vector3_in_place(effect->velocity.lanes);
            } else {
                FUN_0020d400(&effect->anchor,owner,I(params,0x2C));
                FUN_002499a0((u8 *)&effect->velocity,&effect->anchor,owner,params,30.0f);
            }
        } else {
            FUN_0020d400(&effect->anchor,owner,I(params,0x2C));
            FUN_002499a0((u8 *)&effect->velocity,&effect->anchor,owner,params,30.0f);
        }
    }
    position=&effect->position;
    {
        EffectVector *src=&effect->anchor;
        EffectVector *dst=position;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(src)
                      sqc2 vf1,0(dst)}
    }
    if(D_00470570) multiplier=F(D_00470570,0x88F0);
    else if(D_004703F4!=3) multiplier=1.0f;
    else multiplier=1.2f;
    scale_vector4(F(params,0x28)*multiplier,effect->velocity.lanes,effect->velocity.lanes);
    scale_normalize_xyz_copy_and_return_length(F(params,0x1C),work.offset.lanes,effect->velocity.lanes);
    {
        EffectVector *pos=&effect->anchor;
        EffectVector *offset=&work.offset;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(pos)
                      lqc2 vf2,0(offset)
                      vadd.xyz vf1,vf1,vf2
                      sqc2 vf1,0(pos)}
    }
    {
        EffectVector *pos=&effect->position;
        EffectVector *offset=&work.offset;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(pos)
                      lqc2 vf2,0(offset)
                      vadd.xyz vf1,vf1,vf2
                      sqc2 vf1,0(pos)}
    }
    root=FUN_0020b020(side,H(params,0x30),H(params,0x36));
    resource_flags=side?0x04000020u:0x04000010u;
    effect->first_resource=create_ordered_resource_record_with_children(root,resource_flags,0);
    {s32 selected=H(params,0x5E);
    if(selected!=0) {
        root=FUN_0020b020(side,H(params,0x58),(s16)selected);
        resource_flags=side?0x04000020u:0x04000010u;
        effect->second_resource=create_ordered_resource_record_with_children(root,resource_flags,0);
    }
    }
    work.reference.lanes[1]=1.0f;
    work.reference.lanes[3]=1.0f;
    work.reference.lanes[0]=0.0f;
    work.reference.lanes[2]=0.0f;
    normalize_xyz_copy_and_return_length(work.unit.lanes,effect->velocity.lanes);
    {
        EffectVector *unit=&work.unit;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(unit)
                      vsub.xyz vf1,vf0,vf1
                      sqc2 vf1,0(unit)}
    }
    build_half_angle_quaternion(work.quaternion.lanes,work.reference.lanes,work.unit.lanes);
    FUN_00209850(effect->first_resource,(s32)(u32)&work.quaternion);
    if(effect->second_resource!=0) FUN_00209850(effect->second_resource,(s32)(u32)&work.quaternion);
}
