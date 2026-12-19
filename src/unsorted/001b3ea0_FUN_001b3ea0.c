#include "m2c_prelude.h"
void FUN_001e9b00(s32, s32, s32, s32, f32, f32);
typedef struct { f32 a, b, c, d; } V4;
typedef struct { V4 x, y; f32 z0, z1, z2; } M2;
typedef union {
  M2 packet;
  struct {
    u8 ignored00[12];
    u32 kind;
    u32 actor_key;
    u8 ignored14[24];
  } dispatch13;
} ActionDispatch;
void FUN_00218440(s32, M2 *);
void record_character_animation_status_event(s32, void *);
void scale_vector4(f32, f32 *, const f32 *);
extern void (*D_0046849C[])(u8 *);
extern u8 *D_00470570;

void FUN_001b3ea0(u8 *arg0)
{
  ActionDispatch action;
  union { f32 vec[4]; u128 alignment; } v;
  u8 *p;
  u8 *dst;
  u8 *tmp;
  u8 *src;
  p = *((u8 **) (arg0 + 0x1354));
  if ((4.0f + (*((f32 *) (p + 0x1830)))) < (*((f32 *) (p + 0x182C))))
  {
    if ((*((s16 *) (p + 0xCAC))) == 0x14)
    {
      return;
    }
  }
  action.dispatch13.actor_key = *((s32 *) (arg0 + 0x1350));
  action.dispatch13.kind = 1;
  FUN_00218440(0xD, &action.packet);
  FUN_001e9b00(1, 0x53, 0, 0, 0.0f, 1.0f);
  p = *((u8 **) (arg0 + 0x1354));
  if ((*((s16 *) (p + 0xCAC))) == 0x14)
  {
    scale_vector4(3.0f * (*(f32 *)(D_00470570 + 0x88F0) * *(f32 *)(p + 0xC9C)), v.vec, (const f32 *)(p + 0xD0));
    src = *((u8 **) (arg0 + 0x1354));
    dst = arg0 + 0x40;
    tmp = (u8 *)&v;
    src += 0x40;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
lqc2 vf2, 0(tmp)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  }
  *((s8 *) (arg0 + 0xCBD)) = 0;
  *((s32 *) (arg0 + 0xB70)) = *((s16 *) (arg0 + 0xCB4));
  *((s16 *) (arg0 + 0xCB4)) = 1;
  *((s8 *) (arg0 + 0x2004)) = 1;
  *((s8 *) (arg0 + 0x1FFB)) = 1;
  *((s8 *) (arg0 + 0x2006)) = 0;
  D_0046849C[0](arg0);
  record_character_animation_status_event(1, arg0);
}
