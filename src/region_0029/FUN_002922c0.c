#include "m2c_prelude.h"
#include "vector_math.h"
typedef union {s128 align;f32 v[4];} HyperVector;
typedef struct HyperRecord {s32 kind;u32 flags;u8 reserved08[8];f32 position[4];u8 remaining[32];} HyperRecord;
typedef struct HyperProjection {HyperVector screen,view;HyperRecord *record;u8 reserved24[12];} HyperProjection;
extern const u8 D_005AA6F0[];
extern const u8 *D_004708A4;
extern u8 *D_005AA604[];
extern s32 D_005AA730[];
extern HyperProjection *D_005AA734[];
extern HyperProjection D_005AA740[];
extern f32 D_0047042C,D_00470430;
extern f32 __s_abs(f32);
extern s32 FUN_00133dd0(const f32 position[4],f32 *,f32 *,f32 *);
extern s32 evaluate_hyper_control_condition_record(u8 *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
void FUN_002922c0(u8 *context)
{
  f32 x;
  f32 y;
  f32 z;
  HyperVector vector;
  s32 i;
  HyperRecord *record;
  HyperProjection *out;
  f32 best_x;
  f32 best_y;
  f32 wraps;
  f32 width;
  f32 half_width;
  HyperRecord *first_record;
  push_vu_register_state(D_005AA6F0);
  first_record = (HyperRecord *) (context + 0x80);
  D_005AA730[0] = 0;
  D_005AA734[0] = 0;
  i = 0;
  best_x = 100000.0f;
  record = first_record;
  best_y = best_x;
  wraps = (f32) (*((const s8 *) (D_004708A4 + 0x1AE0)));
  width = 4000.0f * wraps;
  half_width = 2000.0f * wraps;
  out = D_005AA740;
  goto test;
  body:
  if ((record->kind != (-1)) && (record->flags & 3))
  {
    {
      f32 *dst = vector.v;
      const f32 *pos = record->position;
      const f32 *origin = (const f32 *) (D_005AA604[0] + 0x11C0);
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(pos)
lqc2 vf2,0(origin)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(dst)
}
    }
    {
      f32 px = vector.v[0];
      if (px < (-half_width))
      {
        vector.v[0] = px + width;
      }
      else
      {
        if (!(px <= half_width))
        {
          vector.v[0] = px - width;
        }
      }
    }
    {
      f32 pz = vector.v[2];
      if (pz < (-half_width))
      {
        vector.v[2] = pz + width;
      }
      else
      {
        if (!(pz <= half_width))
        {
          vector.v[2] = pz - width;
        }
      }
    }
    if (length_xyz(vector.v) <= 3000.0f)
    {
      {
        f32 *dst = vector.v;
        const f32 *pos = record->position;
        /* VU0 macro code */
asm volatile {
lqc2 vf1,0(pos)
vmulax.xyzw acc,vf28,vf1x
vmadday.xyzw acc,vf29,vf1y
vmaddaz.xyzw acc,vf30,vf1z
vmaddw.xyzw vf1,vf31,vf0w
sqc2 vf1,0(dst)
}
      }
      vector.v[1] = -vector.v[1];
      vector.v[2] = -vector.v[2];
      if (FUN_00133dd0(vector.v, &x, &y, &z) && evaluate_hyper_control_condition_record((u8 *) record))
      {
        out->screen.v[0] = x;
        out->screen.v[1] = y;
        out->screen.v[2] = z;
        out->screen.v[3] = 1.0f;
        {
          HyperVector *dst = &out->view;
          const f32 *src = vector.v;
          /* VU0 macro code */
asm volatile {
lqc2 vf1,0(src)
sqc2 vf1,0(dst)
}
        }
        out->record = record;
        ++out;
        x = __s_abs(x - (0.5f * D_0047042C));
        y = __s_abs(y - (0.5f * D_00470430));
        ++D_005AA730[0];
        if (x <= best_x)
        {
          if ((x != best_x) || (y < best_y))
          {
            best_x = x;
            best_y = y;
            D_005AA734[0] = out - 1;
          }
        }
      }
    }
  }

  ++i;
  ++record;
  test:
  if (i < 64)
  {
    goto body;
  }

  pop_vu_register_states(1);
}

