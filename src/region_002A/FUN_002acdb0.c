#include "m2c_prelude.h"
typedef struct {f32 a,b,c,d,e,f;} Six;
typedef struct {f32 x,y;} Pair;
typedef struct { s128 head; f32 a,b,c,d,e,f,g,h,i,j,k,l,m,n; Pair p; f32 q,r; Pair s; } View;
void FUN_0012e100(f32,void *,void *,s32);
void FUN_00131d00(void *,s32,f32,f32);
void compute_projection_scale_and_apply_view(void *,void *,f32);
void configure_view_projection_state(void *,f32,f32);
void *memcpy_00125740(void *,const void *,u32);
void save_vu_matrix_and_load_optional(const void *);
void transform_four_vectors_with_two_global_matrices(s32);
extern u8 D_005BC180[];
extern u8 D_005BCEE0[];
extern View D_005BCF20;
extern f32 D_005BCF30[],D_005BCF34[],D_005BCF38[],D_005BCF3C[],D_005BCF40[],D_005BCF44[],D_005BCF48[],D_005BCF4C[],D_005BCF50[],D_005BCF54[],D_005BCF58[],D_005BCF5C[],D_005BCF60[],D_005BCF64[],D_005BCF70[],D_005BCF74[];
extern Pair D_005BCF68[],D_005BCF78[];
s32 FUN_002acdb0(u8 *arg0, u8 *arg1)
{
  f32 length;
  f32 t;
  s32 second = *((s32 *) ((*((u8 **) (arg1 + 0x2c))) + 8));
  f32 limit;
  u8 *a3 = *((u8 **) arg0);
  View backup;
  s32 first = *((s32 *) a3);
  u8 *s = (second * 0xb0) + (D_005BC180 + (first * 0x160));
  s32 count;
  if (!(*((s32 *) s)))
  {
    *((s32 *) (arg0 + 0x10)) = 0;
    return 1;
  }
  {u8 *resource=*(u8 **)(s+4); u32 tracks=(u32)*(u8 **)(resource+0x14); u32 offset=(u32)*(s32 *)(s+8)*16u; length=(f32)*(s32 *)(offset+tracks+8u);}
  if ((*((s32 *) ((*((u8 **) arg0)) + 12))) != 3)
  {
    *((f32 *) (s + 12)) += *((f32 *) (s + 16));
    if ((*((s32 *) (s + 20))) == 1)
    {
      length -= 1.0f;
      if (!(*((f32 *) (s + 12)) <= length))
      {
        *((f32 *) (s + 12)) = *((f32 *) (s + 12)) - length;
        --(*((s32 *) (s + 20)));
        *((s32 *) (arg0 + 16)) = 0;
        return 1;
      }
      if (*((f32 *) (s + 12)) < 0.0f)
      {
        *((f32 *) (s + 12)) = *((f32 *) (s + 12)) + length;
        --(*((s32 *) (s + 20)));
        *((s32 *) (arg0 + 16)) = 0;
        return 1;
      }
    }
    else
    {
      t = *((f32 *) (s + 12));
      limit = length - 1.0f;
      if (!(t <= limit))
      {
        f32 wrapped = t - length;
        *((f32 *) (s + 12)) = wrapped;
        if (wrapped < 0.0f)
        {
          *((f32 *) (s + 12)) = 0.0f;
        }
        count = *((s32 *) (s + 20));
        if (count != (-1))
        {
          *((s32 *) (s + 20)) = count - 1;
          if ((*((s32 *) (s + 20))) <= 0)
          {
            *((s32 *) (arg0 + 16)) = 0;
            return 1;
          }
        }
      }
      else
      {
        if (t < 0.0f)
        {
          *((f32 *) (s + 12)) = t + length;
          if (!((t + length) <= limit))
          {
            *((f32 *) (s + 12)) = limit;
          }
          count = *((s32 *) (s + 20));
          if (count != (-1))
          {
            *((s32 *) (s + 20)) = count - 1;
            if ((*((s32 *) (s + 20))) <= 0)
            {
              *((s32 *) (arg0 + 16)) = 0;
              return 1;
            }
          }
        }
      }
    }
  }
  {
    void *resource = *(void **)(s+4);
    s32 index = *(s32 *)(s+8);
    f32 time = *(f32 *)(s+12);
    FUN_0012e100(time,s+0x20,resource,index);
  }
  save_vu_matrix_and_load_optional(0);
  backup = D_005BCF20;
  FUN_00131d00(&D_005BCF20, 0, *((f32 *) (s + 0xa0)), *((f32 *) (s + 0xa4)));
  compute_projection_scale_and_apply_view(&D_005BCF20, s + 0x20, 480.0f);
  configure_view_projection_state(&D_005BCF20, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(0);
  {
  u8 *output = s + 0x60;
  /* VU0 macro code */
asm volatile {
sqc2 vf28, 0(output)
sqc2 vf29, 0x10(output)
sqc2 vf30, 0x20(output)
sqc2 vf31, 0x30(output)
}
  }
  memcpy_00125740(D_005BCEE0, s + 0x60, 0x40);
  {
    const View *saved=&backup;
    View *live=&D_005BCF20;
    s128 head=saved->head;
    const Pair *p=(const Pair *)((const u8 *)&backup+0x48);
    Pair *p_out=D_005BCF68;
    const Pair *q=(const Pair *)((const u8 *)&backup+0x58);
    Pair *q_out;
    live->head=head;
    q_out=D_005BCF78;
  {
    f32 t0 = backup.a;
    f32 t1 = backup.b;
    f32 t2 = backup.c;
    f32 t3 = backup.d;
    f32 t4 = backup.e;
    f32 t5 = backup.f;
    *D_005BCF30 = t0;
    *D_005BCF34 = t1;
    *D_005BCF38 = t2;
    *D_005BCF3C = t3;
    *D_005BCF40 = t4;
    *D_005BCF44 = t5;
  }
  {
    f32 t0 = backup.g;
    f32 t1 = backup.h;
    f32 t2 = backup.i;
    f32 t3 = backup.j;
    f32 t4 = backup.k;
    f32 t5 = backup.l;
    *D_005BCF48 = t0;
    *D_005BCF4C = t1;
    *D_005BCF50 = t2;
    *D_005BCF54 = t3;
    *D_005BCF58 = t4;
    *D_005BCF5C = t5;
  }
  {
    f32 t0 = backup.m;
    f32 t1 = backup.n;
    *D_005BCF60 = t0;
    *D_005BCF64 = t1;
  }
  {
    f32 x = p->x;
    f32 y = p->y;
    p_out->x = x;
    p_out->y = y;
  }
  {
    f32 x = backup.q;
    f32 y = backup.r;
    *D_005BCF70 = x;
    *D_005BCF74 = y;
  }
  {
    f32 x = q->x;
    f32 y = q->y;
    q_out->x = x;
    q_out->y = y;
  }
  }
  /* VU0 macro code */
asm volatile {
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
  return 3;
}


