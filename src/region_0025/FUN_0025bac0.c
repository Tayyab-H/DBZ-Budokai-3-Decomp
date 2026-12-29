#include "m2c_prelude.h"
typedef struct {u8 pad[0x30];f32 direction[4];u8 pad40[0x12];s16 callback,mode54,mode56,mode58,resource,scaleMode,flagMode;f32 factor,rate,p68,p6c,p70,p74;f32 p78[4];f32 p88[5];} EffectConfig;
typedef struct {s32 id,pad04;u8 *actor;u32 flags;s32 resource,scale;EffectConfig *config;s16 mode54,mode56;f32 p68,factor,p6c,rate,p74,p88[5],p78[4];} Request;
extern s32 FUN_0020d9b0(void);
extern void *FUN_0020d9f0(s32);
extern void FUN_0025b8f0(u8 *),FUN_0025b4d0(u8 *),FUN_0025b340(u8 *);
extern void *memset_001258f8(void *,s32,u32);
extern f32 normalize_vector3_in_place(f32 *);
extern void (*D_0046AF30[])(Request *);
extern s8 D_004703F4;
extern u8 *D_00470570;
static inline s32 get_effect_scale(s16 mode) {
    s32 scale=0x20;
    switch(mode) {
    case 0: return scale;
    case 1: scale=0x10;break;
    case 2: scale=8;break;
    }
    return scale;
}
void FUN_0025bac0(u8 *actor, EffectConfig *config)
{
  Request r;
  f32 step;
  u8 *scene;
  u8 *out;
  memset_001258f8(&r, 0, 0x58);
  r.id = FUN_0020d9b0();
  r.actor = actor;
  r.config = config;
  r.resource = config->resource;
  r.p68 = config->p68;
  r.scale = get_effect_scale(config->scaleMode);
  r.mode54 = config->mode54;
  scene = D_00470570;
  r.mode56 = config->mode56;
  r.p6c = config->p6c;
  r.p74 = config->p74;
  r.p88[0] = config->p88[0];
  r.p88[1] = config->p88[1];
  r.p88[2] = config->p88[2];
  r.p88[3] = config->p88[3];
  r.p88[4] = config->p88[4];
  r.factor = config->factor;
  if (scene != 0)
  {
    step = *((f32 *) (scene + 0x88f0));
  }
  else
  {
    if (D_004703F4 != 3)
    {
      step = 1.0f;
    }
    else
    {
      step = 1.2f;
    }
  }
  r.rate = config->rate * step;
  r.p78[0] = config->p78[0];
  r.p78[1] = config->p78[1];
  r.p78[2] = config->p78[2];
  r.p78[3] = config->p78[3];
  if (config->flagMode)
  {
    r.flags |= 8;
  }
  if (!(config->factor <= 1.0f))
  {
    r.flags |= 2;
  }
  FUN_0025b8f0((u8 *) (&r));
  FUN_0025b4d0((u8 *) (&r));
  FUN_0025b340((u8 *) (&r));
  out = FUN_0020d9f0(r.id);
  switch (r.config->mode58)
  {
    case 0:
      break;

    case 1:
      scene = out;
    {
      u8 *dest = out + 0x20;
      f32 *source = r.config->direction;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(source)
sqc2 vf1,0(dest)
}
      normalize_vector3_in_place((f32 *) (out + 0x20));
      break;
    }

    case 2:
    {
      u8 *dest;
      u8 *source;
      u8 *peer;
      peer = r.actor;
      source = r.actor;
      dest = out + 0x20;
      peer = *((u8 **) (peer + 0x1354));
      source += 0x650;
      peer += 0x650;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(peer)
lqc2 vf2,0(source)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(dest)
}
      normalize_vector3_in_place((f32 *) (out + 0x20));
      break;
    }

  }

  D_0046AF30[config->callback](&r);
}


