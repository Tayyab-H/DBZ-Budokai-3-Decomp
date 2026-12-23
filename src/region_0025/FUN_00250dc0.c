#include "m2c_prelude.h"
#include <stddef.h>

typedef union { f32 lane[4]; u32 bits[4]; u128 alignment; } EffectVector;
typedef struct Root { u8 pad00[0x38]; s32 count; } Root;
typedef struct Obj_00251C20_a0 HandlerProxy;
typedef struct Actor Actor;
struct Actor {
  u8 pad00[0xB9C]; s32 animation; u8 padBA0[0x7B0];
  s32 side; Actor *peer; u8 pad1358[0x9A4]; s32 condition;
};
typedef struct { u8 pad00[0x50]; f32 phase_step; u8 pad54[0x78]; f32 magnitude; u32 fieldD0; s32 type; u8 padD8[8]; s16 tracking_mode; } EffectConfig;
typedef struct {
  f32 remaining; s16 flags, amount; Actor *actor; EffectConfig *config;
  u8 pad10[0x10]; EffectVector position, movement;
  u32 field40; f32 phase; Root *attached, *extra;
} EffectProxy;
typedef struct {
  EffectVector center; f32 scale; s32 state; u8 pad18[0x1C]; s16 bonus;
} EffectBankCursor;
typedef struct {
  u8 pad00[0x5C]; Root *shared; s16 flags, owning_side, focus_side;
} ModeEffect;
typedef struct {
  EffectVector pos, delta; f32 intensity; s32 category;
  s32 (*callback)(HandlerProxy *, u32, s32); EffectProxy *effect;
  s16 kind, zero; s8 peer_side, actor_side; s16 amount; u32 flags; u8 payload_link[4];
} Impact;
typedef struct {
  f32 *position, *vector; u8 pad08[0x18]; s16 kind, zero; u8 pad24[4]; f32 phase;
} Spark;

typedef char check_actor_side[(offsetof(Actor,side)==0x1350)?1:-1];
typedef char check_actor_cond[(offsetof(Actor,condition)==0x1CFC)?1:-1];
typedef char check_effect_layout[(offsetof(EffectProxy,position)==0x20 && offsetof(EffectProxy,extra)==0x4C)?1:-1];
typedef char check_impact_layout[(sizeof(Impact)==0x40 && offsetof(Impact,flags)==0x38 && offsetof(Impact,amount)==0x36)?1:-1];
typedef char check_spark_layout[(sizeof(Spark)==0x2C && offsetof(Spark,phase)==0x28)?1:-1];

typedef struct {
  u8 header[0x10];
  EffectBankCursor cursor;
  u8 rest[0x480-0x10-sizeof(EffectBankCursor)];
} EffectBankRow;
typedef char check_bank_row[(offsetof(EffectBankRow,cursor)==0x10 && sizeof(EffectBankRow)==0x480)?1:-1];
extern EffectBankRow *D_0046FE4C;
extern ModeEffect *D_0046FE54;
extern u8 *D_00470570;
extern s8 D_004703F4;
extern s32 FUN_00251f30(HandlerProxy *,u32,s32);
extern void FUN_001ea240(void *);
extern void FUN_002183f0(s32,s32);
extern void FUN_00208f70(Root *);
extern void FUN_00209390(Root *);
extern void set_character_render_scalar_disabled(Actor *);
extern f32 distance_between_xyz_points(const f32 *, const f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32, f32 *, const f32 *);
extern s32 advance_pseudorandom_state(s32);
extern void *memset_001258f8(void *,s32,u32);

s32 FUN_00250dc0(u8 *payload)
{
  EffectProxy *proxy=(EffectProxy *)payload;
  s32 deactivate=1;
  EffectConfig *config=proxy->config;
  Actor *actor=proxy->actor;
  s32 flags=proxy->flags;
  s32 side=actor->side;
  EffectBankCursor *mine=&D_0046FE4C[side].cursor;
  EffectBankCursor *theirs=&D_0046FE4C[actor->peer->side].cursor;
  ModeEffect *mode;

  if(flags&0x8000) return 1;
  mode=D_0046FE54;
  if(side!=mode->focus_side) {
    s16 mode_flags=mode->flags;
    if((mode_flags&0x10)||(mode_flags&0x20)) return 1;
  }
  flags=proxy->flags;
  if(!(flags&0x4000) && (proxy->remaining<=12.0f || (flags&0x2000) ||
                        D_0046FE4C[actor->side].cursor.state==-1)) {
    s32 tracking;
    if(D_00470570) tracking=*(s16 *)(D_00470570+0x8944);
    else tracking=0;
    if(tracking) {
      s16 tracking_mode=config->tracking_mode;
      if(tracking_mode==3 || tracking_mode==4) deactivate=0;
    }
    if(deactivate) {
      Root *attached;
      set_character_render_scalar_disabled(proxy->actor);
      attached=proxy->attached;
      if(attached) FUN_00209390(attached);
      proxy->remaining=12.0f;
      proxy->flags|=0x4000;
    }
  }
  if(!(D_0046FE54->flags&0x80)) {
    f32 step,remaining;
    if(D_00470570) step=*(f32 *)(D_00470570+0x88F0);
    else if(D_004703F4!=3) step=1.0f;
    else step=1.2f;
    remaining=proxy->remaining-step;
    proxy->remaining=remaining;
    if(remaining<0.0f) {
      proxy->remaining=0.0f;
      proxy->flags|=(s16)0x8000;
    }
  }
  if(proxy->flags&0x800) {
    Impact hit;
    {
      EffectVector *out=&hit.pos;
      EffectVector *source=&proxy->position;
      /* VU0 macro code */
      asm volatile {
        lqc2 vf1,0(source)
        sqc2 vf1,0(out)
      }
    }
    {
      EffectVector *out=&hit.delta;
      EffectVector *position=&proxy->position;
      EffectVector *source=&proxy->movement;
      /* VU0 macro code */
      asm {
        lqc2 vf1,0(position)
        lqc2 vf2,0(source)
        vsub.xyz vf1,vf1,vf2
        sqc2 vf1,0(out)
      }
    }
    hit.amount=proxy->amount;
    hit.flags=(proxy->flags&0x400)?1:0;
    if(D_0046FE54->flags&0x100) {
      f32 boosted=2.0f*config->magnitude;
      u32 mask=hit.flags;
      s32 combined;
      hit.intensity=boosted;
      combined=proxy->amount+theirs->bonus;
      hit.flags=mask|8;
      mask=hit.flags;
      hit.amount=(s16)combined;
      hit.flags=mask|0x10;
    } else hit.intensity=config->magnitude;
    if((D_0046FE54->flags&0x80) && !(mine->scale<1.0f)) hit.intensity=10.0f*config->magnitude;
    hit.category=2;
    hit.kind=2;
    hit.effect=proxy;
    hit.callback=FUN_00251f30;
    hit.kind=(s16)config->type;
    hit.zero=0;
    hit.peer_side=(s8)actor->peer->side;
    hit.actor_side=(s8)actor->side;
    FUN_001ea240(&hit);
    proxy->flags&=~0x400;
  }

  if(D_0046FE54->flags&0x80) {
    EffectVector direction;
    f32 scale;
    const EffectVector *from=&mine->center;
    const EffectVector *to=&theirs->center;
    f32 distance;
    u32 random;
    scale=mine->scale;
    {
      u32 bits;
      EffectVector *out=&proxy->position;
      /* VU0 macro code */
      asm volatile {
        lqc2 vf1,0(from)
        lqc2 vf2,0(to)
        mfc1 bits,scale
        qmtc2 bits,vf3
        vsub.xyz vf2,vf2,vf1
        vaddax.xyz ACC,vf1,vf0x
        vmaddx.xyz vf1,vf2,vf3x
        sqc2 vf1,0(out)
      }
    }
    distance=distance_between_xyz_points(*(f32 **)(D_00470570+0x264),proxy->position.lane);
    {
      EffectVector *dst=&direction;
      EffectVector *src=&proxy->movement;
      /* VU0 macro code */
      asm {
        lqc2 vf1,0(src)
        sqc2 vf1,0(dst)
      }
    }
    normalize_vector3_in_place(direction.lane);
    {
      EffectVector *dst=&direction;
      /* VU0 macro code */
      asm {
        lqc2 vf1,0(dst)
        vsub.xyz vf1,vf0,vf1
        sqc2 vf1,0(dst)
      }
    }
    scale_vector4(0.01f*distance,direction.lane,direction.lane);
    {
      EffectVector *out=&proxy->position;
      EffectVector *src=&direction;
      /* VU0 macro code */
      asm {
        lqc2 vf1,0(out)
        lqc2 vf2,0(src)
        vadd.xyz vf1,vf1,vf2
        sqc2 vf1,0(out)
      }
    }
    random=(u32)advance_pseudorandom_state(8)&0xFFu;
    if((f32)random/255.0f<0.05f) {
      s32 selector;
      Spark spark;
      EffectVector copy;
      memset_001258f8(&spark,0,sizeof(spark));
      {
        EffectVector *dst=&copy;
        EffectVector *src=&proxy->movement;
        /* VU0 macro code */
        asm {
          lqc2 vf1,0(src)
          sqc2 vf1,0(dst)
        }
      }
      spark.position=proxy->position.lane;
      spark.vector=copy.lane;
      spark.phase=0.0f;
      spark.kind=5;
      spark.zero=0;
      selector=2;
      FUN_002183f0(selector,(s32)(u32)&spark);
    }
  } else if(proxy->flags&0x1000) {
    EffectVector *dst=&proxy->position;
    EffectVector *src=&proxy->movement;
    /* VU0 macro code */
    asm {
      lqc2 vf1,0(dst)
      lqc2 vf2,0(src)
      vadd.xyz vf1,vf1,vf2
      sqc2 vf1,0(dst)
    }
  }
  proxy->phase+=config->phase_step;
  if(!(proxy->phase<=1.0f)) proxy->phase-=1.0f;
  if(proxy->phase<0.0f) proxy->phase+=1.0f;
  if(proxy->attached) {
    FUN_00208f70(proxy->attached);
    if(proxy->attached->count<0) proxy->attached=0;
  }
  if(proxy->extra) {
    FUN_00208f70(proxy->extra);
    if(proxy->extra->count<0) proxy->extra=0;
  }
  {
    Root *shared=D_0046FE54->shared;
    if(shared) {
      if(D_0046FE54->owning_side==actor->side) {
        FUN_00208f70(shared);
        if(D_0046FE54->shared->count<0) D_0046FE54->shared=0;
      }
    }
  }
  return 0;
}
