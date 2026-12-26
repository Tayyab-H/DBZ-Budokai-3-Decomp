#include "m2c_prelude.h"
typedef union {u128 align;f32 f[4];} Vec;
typedef struct Event Event;
struct Event {
    Vec position,source;
    f32 radius;
    u32 value;
    u8 pad28[0xc];
    s8 side;
    u8 pad35[3];
    u32 flags;
    Event *next;
};
typedef struct Candidate Candidate;
struct Candidate { Vec position; f32 distance; u32 flags; Candidate *next; u32 value; };
extern Event *FUN_001ea230(void);
extern f32 dot_product_xyz(const f32 *,const f32 *);
extern void *memset_001258f8(void *,s32,u32);
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32,f32 *,const f32 *);
extern f32 squared_distance_between_xyz_points(const f32 *,const f32 *);
extern u8 *D_00470570;
void build_character_shot_control_candidates(u8 *actor) {
    Event *head,*event;
    s32 remaining,valid;
    Candidate *start,*out,*previous;
    Vec dir,toward;
    *(Candidate **)(actor+0x1ae0)=0;
    memset_001258f8(actor+0x1af0,0,0x200);
    if(*(s16 *)(D_00470570+0x8944)!=0) return;
    head=FUN_001ea230();
    remaining=0;
    if(!head) return;
    valid=0;
    event=head;
    do {
        if(event->side==*(s32 *)(actor+0x1350)) {
            if(!(event->flags&2)) ++remaining;
        }
        event=event->next;
    } while(event);
    if(!remaining) return;
    start=(Candidate *)(actor+0x1af0);
    memset_001258f8(start,0,0x200);
    event=head;
    out=start;
    previous=0;
    do {
        if(event->side==*(s32 *)(actor+0x1350) && !(event->flags&2)) {
            s64 invalid=0;
            f32 length,dist,ratio,radius,distance_squared;
            out->value=event->value;
            out->flags=(event->flags&4)?2:0;
            {
                Vec *from=&event->position;
                Vec *to=&out->position;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(from)
                              sqc2 vf1,0(to)}
            }
            {
                Vec *dst=&dir;
                Vec *from=&event->position;
                Vec *src=&event->source;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(from)
                              lqc2 vf2,0(src)
                              vsub.xyz vf1,vf1,vf2
                              sqc2 vf1,0(dst)}
            }
            length=normalize_vector3_in_place(dir.f);
            if(!(length<=0.0f)) {
                {
                    Vec *dst=&toward;
                    Vec *src=(Vec *)(actor+0x660);
                    Vec *from=&event->position;
                    /* VU0 macro code */
                    asm volatile {lqc2 vf1,0(src)
                                  lqc2 vf2,0(from)
                                  vsub.xyz vf1,vf1,vf2
                                  sqc2 vf1,0(dst)}
                }
                dist=normalize_vector3_in_place(toward.f);
                if(dot_product_xyz(dir.f,toward.f)<=0.0f) {
                    invalid=1;
                    out->flags|=1;
                } else {
                    ratio=dist/length;
                    out->distance=ratio;
                    scale_vector4(length*ratio,dir.f,dir.f);
                    {
                        Vec *dst=&dir;
                        Vec *from=&event->position;
                        /* VU0 macro code */
                        asm volatile {lqc2 vf1,0(dst)
                                      lqc2 vf2,0(from)
                                      vadd.xyz vf1,vf1,vf2
                                      sqc2 vf1,0(dst)}
                    }
                    distance_squared=squared_distance_between_xyz_points((f32 *)(actor+0x660),dir.f);
                    radius=event->radius+*(f32 *)(*(u8 **)(actor+0xbb4)+0x10);
                    if(!(distance_squared<=radius*radius)) invalid=1;
                }
            } else invalid=1;
            if(invalid) out->distance=-1.0f;
            else ++valid;
            if(previous) previous->next=out;
            previous=out;
            ++out;
            --remaining;
        }
        event=event->next;
    } while(event && remaining);
    if(valid>0) *(Candidate **)(actor+0x1ae0)=start;
}
