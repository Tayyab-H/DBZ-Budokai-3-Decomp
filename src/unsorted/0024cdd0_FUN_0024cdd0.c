#include "m2c_prelude.h"
typedef struct Obj {
 f32 timer;
 s16 flags;
 u8 pad6[2];
 u8 *owner;
 u8 padc[0x14];
 u8 pos[16];
 u8 velocity[16];
 u8 goal[16];
 u8 pad50[4];
 u8 *effect;
 u8 *effect2;
} Obj;
void FUN_00208f70(u8 *);
void FUN_0024cb00(Obj *);
f32 squared_distance_between_xyz_points(void *, void *);
extern u8 *D_0046FE4C;
extern s8 D_004703F4;
extern u8 *D_00470570;
s32 FUN_0024cdd0(Obj *p)
{
  u8 *owner = p->owner;
  f32 step;
  f32 remaining;
  s16 flags;
  if (p->flags & 0x8000)
  {
    return 1;
  }
  if (D_00470570)
  {
    step = *((f32 *) (D_00470570 + 0x88F0));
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
  remaining = p->timer - step;
  p->timer = remaining;
  if (remaining < 0.0f)
  {
    if (p->flags & 0x1000)
    {
      FUN_0024cb00(p);
    }
  }
  if ((p->flags & 8) && (squared_distance_between_xyz_points(p->pos, (*((u8 **) (owner + 0x1354))) + 0x660) < 16.0f))
  {
    p->timer = 0.0f;
    p->flags |= -0x8000;
  }
  flags = p->flags;
  if (flags & 0x1000)
  {
    if (!(squared_distance_between_xyz_points(p->pos, p->goal) <= 16.0f))
    {
      u8 *dst = p->pos;
      u8 *src = p->velocity;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
    }
    else
    {
      p->timer = 0.0f;
    }
  }
  else
  {
    if (flags & 8)
    {
      u8 *dst = p->pos;
      u8 *src = p->velocity;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
    }
  }
  if (*((s16 *) (D_0046FE4C + 0x918)))
  {
    flags = p->flags;
    if (!(flags & 8))
    {
      p->flags = flags | 8;
    }
  }
  if (p->effect)
  {
    FUN_00208f70(p->effect);
    if ((*((s32 *) (p->effect + 0x38))) < 0)
    {
      p->effect = 0;
    }
  }
  if (p->effect2)
  {
    FUN_00208f70(p->effect2);
    if ((*((s32 *) (p->effect2 + 0x38))) < 0)
    {
      p->effect2 = 0;
    }
  }
  return 0;
}
