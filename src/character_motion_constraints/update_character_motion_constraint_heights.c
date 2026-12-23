#include "m2c_prelude.h"
typedef struct S0 {
    u8 pad0[0x44];
    f32 f44;
    u8 pad1[0xB40];
    u8 * fB88;
    u8 * fB8C;
    u8 pad2[0x24];
    u8 * fBB4;
    u8 pad3[0xE4];
    f32 fC9C;
    u8 pad4[0xBA4];
    f32 f1844;
    u8 pad5[0x1A0];
    s16 f19E8;
    s16 f19EA;
    s16 f19EC;
    s16 f19EE;
    s16 f19F0;
    u8 pad6[0x2];
    f32 f19F4;
    f32 f19F8;
    f32 f19FC;
    f32 f1A00;
    f32 f1A04;
    f32 f1A08;
    u8 pad7[0x5ED];
    s8 f1FF9;
} S0;  /* arg0 */
typedef struct S1 {
    u8 pad0[0x88F0];
    f32 f88F0;
} S1;  /* D_00470570 */
typedef struct S2 {
    u8 pad0[0x408];
    s32 f408;
} S2;  /* ((S0 *) (arg0))->fB88 */
typedef struct S3 {
    u8 pad0[0x4];
    s16 f4;
    u8 pad1[0xE];
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
} S3;  /* ((S0 *) (arg0))->fB8C */
typedef struct S4 {
    u8 pad0[0x4];
    f32 f4;
    f32 f8;
} S4;  /* ((S0 *) (arg0))->fBB4 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4A;

extern void apply_masked_motion_matrix_offsets(void *, u32);
extern void apply_motion_chain_point_rotation(void *motion, s32 index, const Vec4A *point);
struct CollisionHeightQueryContext {
    S0 *actor;
    s32 mode;
    s16 selector;
    u8 pad0[2];
    f32 surface_weight;
};

extern f32 query_collision_height(f32 x, f32 z, struct CollisionHeightQueryContext *query);
extern void solve_motion_chain_point_constraint(void *motion, s32 index, Vec4A *point, s32 mode);
extern S1 *D_00470570;

static inline f32 clamp_motion_weight(f32 value) {
    f32 limit = 1.0f;
    if (!(value <= limit)) return limit;
    limit = 0.0f;
    if (value < limit) return limit;
    return value;
}

void update_character_motion_constraint_heights(S0 *arg0)
{
  Vec4A sp40;
  Vec4A sp30;
  struct CollisionHeightQueryContext query;
  f32 temp_f0;
  f32 temp_f0_10;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  S0 *new_var2;
  f32 temp_f0_5;
  f32 temp_f0_6;
  f32 temp_f0_7;
  f32 temp_f0_8;
  f32 temp_f0_9;
  f32 temp_f1;
  f32 temp_f2;
  f32 temp_f2_2;
  f32 temp_f2_3;
  f32 var_f1;
  f32 var_f1_2;
  f32 var_f1_3;
  f32 var_f1_4;
  f32 var_f1_5;
  temp_f1 = arg0->fC9C * D_00470570->f88F0;
  if (!(temp_f1 <= 0.0f))
  {
    temp_f2 = 0.35f * temp_f1;
    if (arg0->f19E8 != 0)
    {
      arg0->f19F4 = (f32) (arg0->f19F4 + temp_f2);
    }
    else
    {
      arg0->f19F4 = (f32) (arg0->f19F4 - temp_f2);
    }
    arg0->f19F4 = clamp_motion_weight(arg0->f19F4);
    if (arg0->f19EA != 0)
    {
      arg0->f19F8 = (f32) (arg0->f19F8 + temp_f2);
    }
    else
    {
      arg0->f19F8 = (f32) (arg0->f19F8 - temp_f2);
    }
    arg0->f19F8 = clamp_motion_weight(arg0->f19F8);
    if (arg0->f19EC != 0)
    {
      arg0->f19FC = (f32) (arg0->f19FC + temp_f2);
    }
    else
    {
      arg0->f19FC = (f32) (arg0->f19FC - temp_f2);
    }
    arg0->f19FC = clamp_motion_weight(arg0->f19FC);
    if (arg0->f19EE != 0)
    {
      arg0->f1A00 = (f32) (arg0->f1A00 + temp_f2);
    }
    else
    {
      arg0->f1A00 = (f32) (arg0->f1A00 - temp_f2);
    }
    arg0->f1A00 = clamp_motion_weight(arg0->f1A00);
    if (arg0->f19F0 != 0)
    {
      arg0->f1A04 = (f32) (arg0->f1A04 + temp_f2);
    }
    else
    {
      arg0->f1A04 = (f32) (arg0->f1A04 - temp_f2);
    }
    arg0->f1A04 = clamp_motion_weight(arg0->f1A04);
  }
  apply_masked_motion_matrix_offsets(((u8 *) arg0) + 0x650, 0xF004);
  query.actor = arg0;
  query.selector = -1;
  {
    Vec4A *dst = &sp30;
    const u8 *src = (const u8 *) ((((S2 *) arg0->fB88)->f408 + (((s32) ((S3 *) arg0->fB8C)->f4) * 0x40)) + 0x30);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  {
    Vec4A *dst = &sp40;
    const u8 *src = ((const u8 *) arg0) + 0x670;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  temp_f0_3 = arg0->f1844;
  temp_f1 = sp30.y;
  temp_f2 = arg0->f1A08;
  temp_f0 = 1.5f;
  temp_f0_2 = arg0->f44;
  temp_f0_3 += temp_f0;
  temp_f0_3 -= temp_f0_2;
  temp_f0_3 += temp_f2;
  if (!(temp_f0_3 <= temp_f1))
  {
    query.mode = 2;
    temp_f0_6 = query_collision_height(sp40.x, sp40.z, &query);
    temp_f0_6 += 1.5f;
    temp_f0_6 -= arg0->f44;
    temp_f0_6 += arg0->f1A08;
    if (!(temp_f0_6 <= sp30.y))
    {
      sp30.y = temp_f0_6;
      apply_motion_chain_point_rotation(arg0->fB88, ((S3 *) arg0->fB8C)->f4, &sp30);
    }
  }
  {
    Vec4A *dst = &sp30;
    const u8 *src = (const u8 *) ((((S2 *) arg0->fB88)->f408 + (((s32) ((S3 *) arg0->fB8C)->f18) * 0x40)) + 0x30);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  {
    Vec4A *dst = &sp40;
    const u8 *src = ((const u8 *) arg0) + 0x710;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  query.mode = 0xC;
  temp_f0_7 = query_collision_height(sp40.x, sp40.z, &query);
  temp_f0_7 += ((S4 *) arg0->fBB4)->f8;
  temp_f0_7 -= arg0->f44;
  temp_f0_7 += arg0->f1A08;
  new_var2 = arg0;
  if (!(temp_f0_7 <= (0.1f + sp30.y)))
  {
    sp30.y = temp_f0_7;
    solve_motion_chain_point_constraint(arg0->fB88, ((S3 *) arg0->fB8C)->f18, &sp30, 0);
  }
  else
  {
    if (arg0->f1FF9 == 0)
    {
      ;
      if ((!(new_var2->f19F4 <= 0.0f)) && (temp_f0_7 < (sp30.y - 0.1f)))
      {
        sp30.y -= arg0->f19F4 * (sp30.y - temp_f0_7);
        solve_motion_chain_point_constraint(new_var2->fB88, ((S3 *) new_var2->fB8C)->f18, &sp30, 0);
      }
    }
  }
  {
    Vec4A *dst = &sp30;
    const u8 *src = (const u8 *) ((((S2 *) arg0->fB88)->f408 + (((s32) ((S3 *) arg0->fB8C)->f1A) * 0x40)) + 0x30);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  {
    Vec4A *dst = &sp40;
    const u8 *src = ((const u8 *) arg0) + 0x720;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  query.mode = 0xD;
  temp_f0_8 = query_collision_height(sp40.x, sp40.z, &query);
  temp_f0_8 += ((S4 *) arg0->fBB4)->f8;
  temp_f0_8 -= arg0->f44;
  temp_f0_8 += arg0->f1A08;
  if (!(temp_f0_8 <= (0.1f + sp30.y)))
  {
    sp30.y = temp_f0_8;
    solve_motion_chain_point_constraint(arg0->fB88, ((S3 *) arg0->fB8C)->f1A, &sp30, 0);
  }
  else
  {
    if (arg0->f1FF9 == 0)
    {
      ;
      if ((!(new_var2->f19F8 <= 0.0f)) && (temp_f0_8 < (sp30.y - 0.1f)))
      {
        sp30.y -= new_var2->f19F8 * (sp30.y - temp_f0_8);
        solve_motion_chain_point_constraint(new_var2->fB88, ((S3 *) new_var2->fB8C)->f1A, &sp30, 0);
      }
    }
  }
  {
    Vec4A *dst = &sp30;
    const u8 *src = (const u8 *) ((((S2 *) arg0->fB88)->f408 + (((s32) ((S3 *) arg0->fB8C)->f1C) * 0x40)) + 0x30);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  {
    Vec4A *dst = &sp40;
    const u8 *src = ((const u8 *) arg0) + 0x730;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  temp_f0_3 = arg0->f1844;
  temp_f1 = sp30.y;
  temp_f2 = arg0->f1A08;
  temp_f0_2 = arg0->f44;
  temp_f0 = ((S4 *) arg0->fBB4)->f4;
  temp_f0_3 += temp_f0;
  temp_f0_3 -= temp_f0_2;
  temp_f0_3 += temp_f2;
  if (!(temp_f0_3 <= temp_f1))
  {
    query.mode = 0xE;
    temp_f0_9 = query_collision_height(sp40.x, sp40.z, &query);
    temp_f0_9 += ((S4 *) arg0->fBB4)->f4;
    temp_f0_9 -= arg0->f44;
    temp_f0_9 += arg0->f1A08;
    if (!(temp_f0_9 <= sp30.y))
    {
      sp30.y = temp_f0_9;
      solve_motion_chain_point_constraint(arg0->fB88, ((S3 *) arg0->fB8C)->f14, &sp30, 1);
    }
  }
  {
    Vec4A *dst = &sp30;
    const u8 *src = (const u8 *) ((((S2 *) arg0->fB88)->f408 + (((s32) ((S3 *) arg0->fB8C)->f1E) * 0x40)) + 0x30);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  {
    Vec4A *dst = &sp40;
    const u8 *src = ((const u8 *) arg0) + 0x740;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  temp_f1 = sp30.y;
  temp_f2 = new_var2->f1A08;
  temp_f0_3 = new_var2->f1844;
  temp_f0 = ((S4 *) new_var2->fBB4)->f4;
  temp_f0_2 = new_var2->f44;
  temp_f0_3 += temp_f0;
  temp_f0_3 -= temp_f0_2;
  temp_f0_3 += temp_f2;
  if (!(temp_f0_3 <= temp_f1))
  {
    query.mode = 0xF;
    temp_f0_10 = query_collision_height(sp40.x, sp40.z, &query);
    temp_f0_10 += ((S4 *) arg0->fBB4)->f4;
    temp_f0_10 -= arg0->f44;
    temp_f0_10 += arg0->f1A08;
    if (!(temp_f0_10 <= sp30.y))
    {
      sp30.y = temp_f0_10;
      solve_motion_chain_point_constraint(arg0->fB88, ((S3 *) arg0->fB8C)->f16, &sp30, 1);
    }
  }
}

