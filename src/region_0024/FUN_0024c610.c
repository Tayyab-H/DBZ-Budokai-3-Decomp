#include "m2c_prelude.h"
#include <stddef.h>
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct Root Root;
typedef struct Obj_00251C20_a0 HandlerProxy;
typedef struct Actor Actor;
struct Actor { u8 pad00[0x1350]; s32 side; Actor *peer; };
typedef struct { u8 pad00[0xd4]; s32 kind; } Config;
typedef struct {
    f32 remaining; s16 flags,amount; Actor *actor; Config *config;
    u8 pad10[0x10]; Vector pos,movement;
    u8 pad40[4]; Root *attached; u32 field48; f32 time,elapsed;
} Proxy;
typedef struct {
    Vector pos,delta; f32 intensity; u8 pad24[4];
    s32 (*callback)(HandlerProxy *,u32,s32); Proxy *effect;
    s16 kind,zero; s8 peer_side,actor_side; s16 amount; u32 flags; u8 payload_link[4];
} Impact;
typedef char check[(sizeof(Impact)==0x40 && offsetof(Proxy,pos)==0x20 && offsetof(Proxy,attached)==0x44 && offsetof(Proxy,time)==0x4c)?1:-1];
extern u8 *D_00470570;
extern s8 D_004703F4;
extern void FUN_001ea240(void *);
extern void FUN_00208f70(Root *);
extern s32 FUN_00251f30(HandlerProxy *,u32,s32);
s32 FUN_0024c610(Proxy *p)
{
    Config *config=p->config;
    Actor *actor=p->actor;
    s32 gate;
    f32 step,time;
    if(p->flags&0x8000) return 1;
    if(D_00470570) {
        s32 active=0;
        if(*(s8 *)(D_00470570+0x8ab2)!=0 && !(*(f32 *)(D_00470570+0x891c)<=0.0f)) active=1;
        gate=active?1:0;
    } else gate=0;
    if(gate) return 0;
    if(D_00470570) step=*(f32 *)(D_00470570+0x88f0);
    else if(D_004703F4!=3) step=1.0f;
    else step=1.2f;
    time=p->remaining-step;
    p->remaining=time;
    if(time<0.0f) {
        p->remaining=0.0f;
        p->flags|=0x8000;
    }
    if(p->flags&0x800) {
        Impact hit;
        {
            Vector *dst=&hit.pos;
            Vector *src=&p->pos;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(src)
                sqc2 vf1,0(dst)
            }
        }
        {
            Vector *dst=&hit.delta;
            Vector *left=&p->pos;
            Vector *right=&p->movement;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(left)
                lqc2 vf2,0(right)
                vsub.xyz vf1,vf1,vf2
                sqc2 vf1,0(dst)
            }
        }
        hit.amount=p->amount;
        hit.intensity=p->time;
        hit.callback=FUN_00251f30;
        hit.effect=p;
        hit.kind=(s16)config->kind;
        hit.zero=0;
        hit.peer_side=(s8)actor->peer->side;
        hit.actor_side=(s8)actor->side;
        hit.flags=(p->flags&0x400)?1:0;
        hit.flags|=4;
        hit.flags|=0x40;
        FUN_001ea240(&hit);
        p->flags&=~0x400;
    }
    if(!(p->elapsed<=40.0f) && (p->flags&0x1000)) {
        Vector *dst=&p->pos;
        Vector *src=&p->movement;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(dst)
            lqc2 vf2,0(src)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dst)
        }
    }
    { f32 elapsed_step;
    if(D_00470570) elapsed_step=*(f32 *)(D_00470570+0x88f0);
    else if(D_004703F4!=3) elapsed_step=1.0f;
    else elapsed_step=1.2f;
    p->elapsed+=elapsed_step; }
    if(p->attached) {
        FUN_00208f70(p->attached);
        if(*(s32 *)((u8 *)p->attached+0x38)<0) {
            p->attached=0;
            return 1;
        }
    }
    return 0;
}
