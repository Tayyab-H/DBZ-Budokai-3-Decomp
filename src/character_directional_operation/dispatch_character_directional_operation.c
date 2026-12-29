#include "m2c_prelude.h"
typedef union {u128 q;f32 f[4];} Vector;
typedef struct {Vector *position;Vector *direction;u8 unknown[0x24];} Request;
extern void *memset_001258f8(void *,s32,u32);
extern f32 normalize_vector3_in_place(f32 *);
extern void (*D_00469C70[17])(Request *);
void dispatch_character_directional_operation(s32 code, u8 *actor)
{
  Request request;
  Vector position;
  Vector direction;
  Vector *position_ptr;
  int peer_offset;
  Request copy;
  s32 self = 0;
  s32 other = -1;
  s32 reverse = 0;
  unsigned int quotient;
  float half_scale;
  s32 rem;
  s32 digit;
  quotient = code / 1000000;
  rem = code % 1000000;
  if (quotient == 1)
  {
    reverse = 1;
  }
  digit = rem / 10000;
  rem %= 10000;
  if (digit > 0)
  {
    other = digit - 1;
  }
  digit = rem / 100;
  rem %= 100;
  if (digit > 0)
  {
    self = digit - 1;
  }
  if (other == (-1))
  {
    {
      u8 *src = (actor + (self * 16)) + 0x650;
      Vector *out = &position;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(src)
sqc2 vf1,0(out)
}
    }
    {
      Vector *out = &direction;
      u8 *peer = (*((u8 **) (actor + 0x1354))) + 0x650;
      u8 *origin = actor + 0x650;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(peer)
lqc2 vf2,0(origin)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
    }
    if (reverse)
    {
      Vector *p = &direction;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(p)
vsub.xyz vf1,vf0,vf1
sqc2 vf1,0(p)
}
    }
  }
  else
  {
    {
      u8 *peer;
      f32 half;
      u8 *first;
      Vector *out;
      u8 *second;
      unsigned long long bits;
      peer = *((u8 **) (actor + 0x1354));
      first = actor + (self * 16);
      half_scale = 0.5f;
      peer_offset = other * 16;
      position_ptr = &position;
      first += 0x650;
      second = (peer + peer_offset) + 0x650;
      out = position_ptr;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(first)
lqc2 vf2,0(second)
mfc1 bits,half_scale
qmtc2 bits,vf3
vsub.xyz vf2,vf2,vf1
vaddax.xyz acc,vf1,vf0x
vmaddx.xyz vf1,vf2,vf3x
sqc2 vf1,0(out)
}
    }
    {
      unsigned int other_offset;
      s32 self_offset;
      Vector *out = &direction;
      u8 *origin;
      u8 *peer = ((*((u8 **) (0x1354 + actor))) + (other * 16)) + 0x650;
      self_offset = self * 16;
      ;
      ;
      origin = (actor + self_offset) + 0x650;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(peer)
lqc2 vf2,0(origin)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
    }
    if (reverse)
    {
      Vector *p = &direction;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(p)
vsub.xyz vf1,vf0,vf1
sqc2 vf1,0(p)
}
    }
  }
  normalize_vector3_in_place(direction.f);
  memset_001258f8(&request, 0, 0x2c);
  request.position = &position;
  request.direction = &direction;
  copy = request;
  if ((rem >= 0) && (rem < 17))
  {
    D_00469C70[rem](&copy);
  }
}


