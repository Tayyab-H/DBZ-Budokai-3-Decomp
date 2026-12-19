#include "m2c_prelude.h"

u32 advance_pseudorandom_state();
f32 distance_between_xyz_points();
extern f32 D_00470154;
extern u8 *D_00470570;
extern s32 D_0051CD20[];
extern u8 D_005C2060[];
extern u8 D_005C2074[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
static inline f32 clamp_one(f32 x)
{
  if (!(x <= 1.0f))
  {
    x = 1.0f;
  }
  return x;
}

typedef struct
{
  s32 id;
  s32 pos;
  s32 state;
  s32 timer;
  s32 count;
  f32 scale;
} Obj;

s32 FUN_002cf500(Obj *arg0)
{
  f32 scale;
  f32 ratio;
  s32 *slot;
  slot = (s32 *) (D_005C2060 + (arg0->id * 0x28));
  if ((*slot) != 0)
  {
    return 0;
  }
  (*slot)++;
  scale = 0.1f + (((f32) ((advance_pseudorandom_state(0x20) % 10U) + 1)) / 20.0f);
  *((s32 *) (D_005C2074 + (arg0->id * 0x28))) = 0;
  arg0->state = D_0051CD20[0] << 4;
  arg0->timer = 0;
  arg0->count = 0;
  ratio = D_00470154 / distance_between_xyz_points(*((s32 *) (D_00470570 + 0x264)), arg0->pos);
  arg0->scale = scale * ((ratio > 1.0f) ? (1.0f) : (ratio));
  return 1;
}






