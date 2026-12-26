#include "m2c_prelude.h"
#include <stddef.h>
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct Root Root;
typedef struct Obj_00251C20_a0 HandlerProxy;
typedef struct Actor Actor;
struct Actor { u8 pad00[0x1350]; s32 side; Actor *peer; u8 pad1358[0x9a4]; s32 condition; };
typedef struct { u8 pad00[0xd0]; f32 rate; s32 kind; } Config;
typedef struct {
    f32 field00; s16 flags,amount; Actor *actor; Config *config;
    Vector position, movement;
    u8 pad30[0x14]; Root *attached; u32 field48; f32 time,elapsed;
} Proxy;
typedef struct {
    Vector pos,delta; f32 intensity; u8 pad24[4];
    s32 (*callback)(HandlerProxy *,u32,s32); Proxy *effect;
    s16 kind,zero; s8 peer_side,actor_side; s16 amount; u32 flags; u8 payload_link[4];
} Impact;
typedef struct { u8 pad[0x24]; s32 status; u8 rest[0x458]; } Bank;
typedef char check[(sizeof(Impact)==0x40 && offsetof(Proxy,attached)==0x44 && offsetof(Proxy,time)==0x4c && sizeof(Bank)==0x480)?1:-1];
extern Bank *D_0046FE4C;
extern s8 D_004703F4;
extern u8 *D_00470570;
extern void FUN_001ea240(void *);
extern void FUN_00208f70(Root *);
extern void set_record_word_0x38_to_minus_one(Root *);
extern s32 FUN_00251f30(HandlerProxy *,u32,s32);
s32 FUN_0024f7f0(Proxy *p) {
    Config *config;
    Actor *actor;
    s16 flags;
    s32 side;
    u8 *mine;
    f32 step,time;
    actor=p->actor;
    flags=p->flags;
    config=p->config;
    side=actor->side;
    mine=(u8 *)&D_0046FE4C[side]+0x10;
    if(flags&0x800) {
        Impact hit;
        {
            Vector *out=&hit.pos;
            Vector *src=&p->movement;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(src)
                sqc2 vf1,0(out)
            }
        }
        {
            Vector *out=&hit.delta;
            Vector *src=&p->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(src)
                sqc2 vf1,0(out)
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
        hit.flags|=8;
        hit.flags|=0x10;
        hit.flags|=0x20;
        if(actor->condition==0x2a) hit.flags|=0x40;
        FUN_001ea240(&hit);
        p->flags&=~0x400;
    }
    if(actor->condition!=0x2a && !(p->flags&0x2000) && *(s32 *)(mine+0x14)==-1) {
        if(p->attached) {
            set_record_word_0x38_to_minus_one(p->attached);
            p->attached=0;
            return 1;
        }
    }
    if(D_00470570) step=*(f32 *)(D_00470570+0x88f0);
    else if(D_004703F4!=3) step=1.0f;
    else step=1.2f;
    p->time+=config->rate*step;
    if(D_00470570) step=*(f32 *)(D_00470570+0x88f0);
    else if(D_004703F4!=3) step=1.0f;
    else step=1.2f;
    time=p->elapsed+step;
    p->elapsed=time;
    if(!(time<=32.0f)) {
        if(p->flags&0x800) p->flags&=~0x800;
    }
    if(p->attached) {
        FUN_00208f70(p->attached);
        if(*(s32 *)((u8 *)p->attached+0x38)<0) {
            p->attached=0;
            return 1;
        }
    }
    return 0;
}
