#include "m2c_prelude.h"
typedef union { s128 q; f32 f[4]; } GlareVec;
typedef struct { GlareVec v[4]; } GlareQuad;
typedef struct { GlareVec v[7]; } GlareColors;
typedef struct { f32 f[7]; } GlareScale;
typedef struct { u8 pad[0x10]; f32 x,y,active; u8 pad1c[8]; f32 opacity; const void *resource; } GlareParams;
typedef struct { u8 pad[0x30]; GlareParams effect; } GlareActor;
extern GlareVec D_0044B610;
extern GlareQuad D_0044B620,D_0044B710;
extern GlareColors D_0044B660;
extern GlareScale D_0044B6D0,D_0044B6F0;
extern f32 D_0047042C,D_00470430,D_0047040C,D_00470410;
extern s32 D_00470238;
extern u8 D_003F0800[];
extern s32 update_render_state_token_pair(s32,u32);
extern void queue_zbuf_register_update(s32,s32);
extern void set_resource_translation_context(const void *,s32);
extern void set_render_dispatch_mode(s32);
extern void FUN_00136870(s32,s32,const f32 *,s32,s32,s32);
extern void save_vu_matrix_and_load_optional(void *);
extern void FUN_0013b8d0(f32);
extern void scale_vector4(f32,f32 *,const f32 *);
extern void FUN_001374a0(const void *,const void *);
extern void flush_render_packet_batch(void);

void FUN_001f0a50(GlareActor *actor)
{
  GlareVec *corner;
  GlareParams *effect = &actor->effect;
  f32 distance;
  f32 *distance_row;
  GlareVec *axis_ptr;
    GlareVec *color_row;
    GlareVec *center_ptr;
  f32 (*size_row)[7];
  GlareVec *origin_ptr;
  if (!(effect->active < 0.0f))
  {
    GlareVec center;
    GlareQuad texcoords;
    GlareColors colors;
    GlareScale distances;
    GlareScale sizes;
    GlareVec origin;
    GlareVec axis;
    GlareVec color;
    GlareQuad quad;
    GlareVec shift;
    s32 old;
    s32 i;
    s32 j;
    GlareVec *color_table;
    f32 *distance_table;
    f32 *size_table;
    center = D_0044B610;
    center.f[0] = D_0047042C / 2.0f;
    center.f[1] = D_00470430 / 2.0f;
    texcoords = D_0044B620;
    colors = D_0044B660;
    distances = D_0044B6D0;
    sizes = D_0044B6F0;
    size_row = &sizes.f;
    color_row = colors.v;
    size_table = *size_row;
    distance_table = distances.f;
    size_row = &sizes.f;
    size_table = *size_row;
    {
      GlareVec *dst = &origin;
      /* VU0 macro code */
asm volatile {
sqc2 vf0,0(dst)
}
    }
    origin.f[0] = (effect->x * D_0047042C) / D_0047040C;
    origin.f[1] = (effect->y * D_00470430) / D_00470410;
    center_ptr = &center;
    {
      GlareVec *a = center_ptr;
      GlareVec *b = origin_ptr = &origin;
      GlareVec *dst = axis_ptr = &axis;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(a)
lqc2 vf2,0(b)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(dst)
}
    }
    color_table = color_row;
    old = update_render_state_token_pair(0, 0x30000);
    queue_zbuf_register_update(2, 1);
    D_00470238 = 0;
    set_resource_translation_context(effect->resource, 0x02003000);
    set_render_dispatch_mode(1);
    for (i = 0; i < 7; ++i)
    {
      f32 size;
      s32 texture;
      color = color_table[i];
      size = size_table[i];
      color.f[3] *= effect->opacity;
      if (i != 0)
      {
        texture = 100;
      }
      else
      {
        texture = 101;
      }
      FUN_00136870(1, 0x926, color.f, texture, 0x48, 0);
      quad = D_0044B710;
      quad.v[0].f[0] = -size;
      quad.v[0].f[1] = -size;
      quad.v[1].f[0] = size;
      quad.v[1].f[1] = -size;
      quad.v[2].f[1] = size;
      quad.v[2].f[0] = -size;
      quad.v[3].f[0] = size;
      quad.v[3].f[1] = size;
      for (j = 0; j < 4; ++j)
      {
        save_vu_matrix_and_load_optional(D_003F0800);
        FUN_0013b8d0(0.001f * (effect->x / ((f32) (i + 1))));
        {
          GlareVec *src;
          GlareVec *dst = &quad.v[j];
          src = &quad.v[j];
          /* VU0 macro code */
asm volatile {
lqc2 vf1,0(src)
vmulax.xyzw ACC,vf28,vf1x
vmadday.xyzw ACC,vf29,vf1y
vmaddz.xyz vf1,vf30,vf1z
sqc2 vf1,0(dst)
vmove.xyzw vf28,vf24
vmove.xyzw vf29,vf25
vmove.xyzw vf30,vf26
vmove.xyzw vf31,vf27
}
        }
        distance_row = distance_table;
        distance = distance_row[i];
        scale_vector4(distance, shift.f, axis.f);
        {
          GlareVec *a = &shift;
          GlareVec *b = &origin;
          /* VU0 macro code */
asm volatile {
lqc2 vf1,0(a)
lqc2 vf2,0(b)
vadd.xyz vf1,vf1,vf2
sqc2 vf1,0(a)
}
        }
        corner = &quad.v[j];
        {
          GlareVec *a = corner;
          GlareVec *b = &shift;
          /* VU0 macro code */
asm volatile {
lqc2 vf1,0(a)
lqc2 vf2,0(b)
vadd.xyz vf1,vf1,vf2
sqc2 vf1,0(a)
}
          FUN_001374a0(&quad.v[j], &texcoords.v[j]);
        }
      }

      flush_render_packet_batch();
    }

    set_render_dispatch_mode(0);
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(0, old);
  }
}


