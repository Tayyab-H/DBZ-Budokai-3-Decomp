#include "m2c_prelude.h"
#include <stddef.h>
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct Root Root;
typedef struct Obj_00251C20_a0 HandlerProxy;
typedef struct Actor Actor;
struct Actor {u8 pad[0x1350];s32 side;Actor *peer;};
typedef struct {u8 pad[0xcc];f32 magnitude;u32 unused; s32 kind;} Config;
typedef struct {f32 remaining;s16 flags,amount;Actor *actor;Config *config;u8 pad10[0x10];Vector pos,movement;u8 pad40[8];Root *first,*second;} Proxy;
typedef struct {Vector pos,delta;f32 intensity;u8 pad24[4];s32 (*callback)(HandlerProxy*,u32,s32);Proxy *effect;s16 kind,zero;s8 peer_side,actor_side;s16 amount;u32 flags;u8 payload_link[4];} Impact;
typedef char check[(sizeof(Impact)==0x40&&offsetof(Proxy,pos)==0x20&&offsetof(Proxy,first)==0x48&&offsetof(Proxy,second)==0x4c&&offsetof(Config,magnitude)==0xcc&&offsetof(Config,kind)==0xd4)?1:-1];
extern u8 *D_00470570;
extern s8 D_004703F4;
extern void set_character_render_scalar_disabled(Actor*);
extern void FUN_00208f70(Root*),FUN_00209390(Root*);
extern void FUN_001ea240(void*);
extern s32 FUN_00251f30(HandlerProxy*,u32,s32);
s32 FUN_0024bfa0(Proxy *p)
{
 s32 flags=p->flags;
 Config *config=p->config;
 Actor *actor=p->actor;
 f32 step,time;
 if(flags&0x8000)return 1;
 if(!(flags&0x4000)&&(p->remaining<=12.0f || flags&0x2000)){
   set_character_render_scalar_disabled(p->actor);
   if(p->first)FUN_00209390(p->first);
   if(p->second)FUN_00209390(p->second);
   p->remaining=12.0f;p->flags|=0x4000;
 }
 if(D_00470570)step=*(f32 *)(D_00470570+0x88f0);
 else if(D_004703F4!=3)step=1.0f;else step=1.2f;
 time=p->remaining-step;p->remaining=time;
 if(time<0.0f){p->remaining=0.0f;p->flags|=(s16)0x8000;}
 if(p->flags&0x800){
   Impact hit;
   {
     Vector *dst=&hit.pos;
     Vector *src=&p->pos;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(src)
     sqc2 vf1,0(dst)}
   }
   {
     Vector *dst=&hit.delta;
     Vector *left=&p->pos;
     Vector *right=&p->movement;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(left)
     lqc2 vf2,0(right)
     vsub.xyz vf1,vf1,vf2
     sqc2 vf1,0(dst)}
   }
   hit.amount=p->amount;hit.intensity=config->magnitude;hit.callback=FUN_00251f30;hit.effect=p;
   hit.kind=(s16)config->kind;hit.zero=0;hit.peer_side=(s8)actor->peer->side;hit.actor_side=(s8)actor->side;
   hit.flags=(p->flags&0x400)?1:0;hit.flags|=4;
   FUN_001ea240(&hit);p->flags&=~0x400;
 }
 if(p->flags&0x1000){
   Vector *dst=&p->pos;
   Vector *src=&p->movement;
   /* VU0 macro code */
   asm volatile {lqc2 vf1,0(dst)
   lqc2 vf2,0(src)
   vadd.xyz vf1,vf1,vf2
   sqc2 vf1,0(dst)}
 }
 if(p->first){FUN_00208f70(p->first);if(*(s32 *)((u8*)p->first+0x38)<0)p->first=0;}
 if(p->second){FUN_00208f70(p->second);if(*(s32 *)((u8*)p->second+0x38)<0)p->second=0;}
 return 0;
}
