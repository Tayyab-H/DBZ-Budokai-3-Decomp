#include "m2c_prelude.h"
typedef struct { f32 x,y,z,w; } Vec __attribute__((aligned(16)));
typedef struct { Vec rot,pos,scale; } Pose;
typedef struct { Pose pose; u8 tail[16]; } Key;
typedef struct { f32 matrix[16]; Vec rot,pos,scale; u8 tail[16]; } Joint;
typedef struct { u8 pad0[0x418]; s32 count; u8 pad41c[0x10]; Key *first; u8 pad430[0x1c]; Key *second; u8 pad450[0xc]; Joint *joints; } Object;
extern void lerp_motion_quaternion_shortest_arc(Vec *,const Vec *,const Vec *,f32);
extern void normalize_motion_quaternion(Vec *,const Vec *);
extern void write_motion_matrix_from_quaternion(f32 *,const Vec *,const Vec *);
void apply_motion_object_blend(Object *o,f32 mix,f32 weight) {
    s32 i,j;
    Key tmp;
    Joint *joint;
    Pose *source;
    if(weight==0.0f) {
        for(i=0;i<o->count;i++) {
            Joint *p=&o->joints[i];
            write_motion_matrix_from_quaternion(p->matrix,&p->rot,&p->pos);
        }
        return;
    }
    if(o->second==0) mix=0.0f;
    for(j=0;j<o->count;j++) {
        joint=&o->joints[j];
        if(mix==0.0f) source=&o->first[j].pose;
        else if(mix==1.0f) source=&o->second[j].pose;
        else {
            lerp_motion_quaternion_shortest_arc(&tmp.pose.rot,&o->first[j].pose.rot,&o->second[j].pose.rot,mix);
            {
                u32 bits;
                Vec *right=&o->second[j].pose.pos;
                Vec *left=&o->first[j].pose.pos;
                Vec *out=&tmp.pose.pos;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    mfc1 bits, mix
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz ACC, vf1, vf0
                    vmaddx.xyz vf1, vf2, vf3
                    sqc2 vf1, 0(out)
                }
            }
            tmp.pose.pos.w=1.0f;
            {
                u32 bits;
                Vec *right=&o->second[j].pose.scale;
                Vec *left=&o->first[j].pose.scale;
                Vec *out=&tmp.pose.scale;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    mfc1 bits, mix
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz ACC, vf1, vf0
                    vmaddx.xyz vf1, vf2, vf3
                    sqc2 vf1, 0(out)
                }
            }
            tmp.pose.scale.w=1.0f;
            source=&tmp.pose;
        }
        if(weight==1.0f) {
            {
                Vec *out=&joint->rot;
                Vec *in=&source->rot;
                /* VU0 macro code */
                asm volatile { lqc2 vf1, 0(in)
                    sqc2 vf1, 0(out)
                }
            }
            {
                Vec *out=&joint->pos;
                Vec *in=&source->pos;
                /* VU0 macro code */
                asm volatile { lqc2 vf1, 0(in)
                    sqc2 vf1, 0(out)
                }
            }
            {
                Vec *out=&joint->scale;
                Vec *in=&source->scale;
                /* VU0 macro code */
                asm volatile { lqc2 vf1, 0(in)
                    sqc2 vf1, 0(out)
                }
            }
        } else {
            lerp_motion_quaternion_shortest_arc(&joint->rot,&joint->rot,&source->rot,weight);
            {
                u32 bits;
                Vec *out=&joint->pos;
                Vec *left=&joint->pos;
                Vec *right=&source->pos;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    mfc1 bits, weight
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz ACC, vf1, vf0
                    vmaddx.xyz vf1, vf2, vf3
                    sqc2 vf1, 0(out)
                }
            }
            {
                u32 bits;
                Vec *out=&joint->scale;
                Vec *left=&joint->scale;
                Vec *right=&source->scale;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(left)
                    lqc2 vf2, 0(right)
                    mfc1 bits, weight
                    qmtc2 bits, vf3
                    vsub.xyz vf2, vf2, vf1
                    vaddax.xyz ACC, vf1, vf0
                    vmaddx.xyz vf1, vf2, vf3
                    sqc2 vf1, 0(out)
                }
            }
        }
        normalize_motion_quaternion(&joint->rot,&joint->rot);
        write_motion_matrix_from_quaternion(joint->matrix,&joint->rot,&joint->pos);
    }
}


