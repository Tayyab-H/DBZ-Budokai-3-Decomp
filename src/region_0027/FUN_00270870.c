#include "m2c_prelude.h"
typedef struct { f32 sample[4]; } Vec;
typedef struct { s128 a,b; } Color;
typedef struct { u8 pad[0x1C]; s32 *records; } Owner;
s32 acquire_render_record_buffer(s32, f32);
#define acquire_record(timeline, time) ((u8 *) (u32) acquire_render_record_buffer((timeline), (time)))
void apply_render_color_record(const void *);
void apply_render_position_vector(const f32 [4]);
void enqueue_render_graph_record(s32, s32);
static inline void enqueue_record(u8 *record, s32 prepare)
{
  enqueue_render_graph_record((s32) (u32) record, prepare);
}
struct RenderStateRecord;
void load_default_render_state_record(struct RenderStateRecord *);
void pop_render_state_record(void);
void push_render_state_record(const struct RenderStateRecord *);
void render_record_if_active(void *);
extern Vec D_00452F70;
extern Color D_00452F80;
extern s8 D_0046B4C0[];
extern f32 D_00470018;
extern u8 *D_004707FC;
#define I(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
void FUN_00270870(void)
{
  u8 *spCC;
  s32 spB0;
  s32 spA0;
  Vec pos;
  Color color;
  s32 v;
  s32 a;
  s32 t;
  Owner *s4;
  u8 *new_var;
  s32 off;
  s32 i;
  u8 *s3;
  u8 *r;
  u8 *r5;
  u8 *r6;
  u8 *q;
  u8 *base;
  s8 *tab;
  s32 idx;
  s4 = (Owner *) (*((u8 **) (((u8 *) D_004707FC) + 0x20)));
  pos = D_00452F70;
  pos.sample[1] = -D_00470018;
  push_render_state_record(0);
  apply_render_position_vector(pos.sample);
  spCC = 0;
  spB0 = 0;
  s3 = 0;
  spA0 = 0;
  pos.sample[1] = D_00470018;
  do
  {
    if ((spB0 == 0) && ((*((s32 *) (((u8 *) D_004707FC) + 0x4C))) == 0))
    {
      apply_render_position_vector(pos.sample);
    }
    else
    {
      base = D_004707FC + spA0;
      if ((*((s32 *) (((u8 *) base) + 0x75C))) >= 0)
      {
        i = 0;
        off = 0;
        tab = D_0046B4C0;
        do
        {
          a = *((s32 *) (((u8 *) (D_004707FC + off)) + 0x69C));
          if (a < 0)
          {
            v = -1;
          }
          else
          {
            if (a < (*((s32 *) (((u8 *) D_004707FC) + 0x58))))
            {
              v = *((s16 *) (((u8 *) (D_004707FC + (a * 2))) + 0x134));
            }
            else
            {
              v = -1;
            }
          }
          if ((*((s32 *) (((u8 *) base) + 0x75C))) == v)
          {
            push_render_state_record(0);
            idx = *tab;
            if (idx < 0)
            {
              pop_render_state_record();
            }
            else
            {
              if (i != (*((s32 *) (((u8 *) D_004707FC) + 0x50))))
              {
                color = D_00452F80;
                apply_render_color_record(&color);
                r = acquire_record(*((s32 *) (((u8 *) s4->records) + (idx * 4))), 0.0f);
                r5 = acquire_record(*((s32 *) (((u8 *) s4->records) + 0xE0)), 0.0f);
                r6 = acquire_record(*((s32 *) (((u8 *) s4->records) + 0x44)), 0.0f);
                *((s16 *) (((u8 *) r6) + 0x18)) = *((s16 *) (((u8 *) r) + 0x18));
                *((f32 *) (((u8 *) r6) + 0x40)) = *((f32 *) (((u8 *) r) + 0x40));
                *((f32 *) (((u8 *) r6) + 0x44)) = *((f32 *) (((u8 *) r) + 0x44));
                *((f32 *) (((u8 *) r6) + 0x48)) = *((f32 *) (((u8 *) r) + 0x48));
                *((f32 *) (((u8 *) r6) + 0x4C)) = *((f32 *) (((u8 *) r) + 0x4C));
                enqueue_record(r, 1);
                render_record_if_active(r5);
                render_record_if_active(r6);
                enqueue_record(r5, 1);
                enqueue_record(r6, 1);
              }
              else
              {
                r = acquire_record(*((s32 *) (((u8 *) s4->records) + (idx * 4))), 0.0f);
                if ((*((s32 *) (((u8 *) (*((u8 **) (((u8 *) D_004707FC) + 0x18)))) + 0x34))) != 0)
                {
                  push_render_state_record(0);
                  load_default_render_state_record(0);
                  s3 = acquire_record(*((s32 *) (((u8 *) s4->records) + 0x40)), 0.0f);
                  q = acquire_record(*((s32 *) (((u8 *) s4->records) + 0xDC)), 0.0f);
                  spCC = q;
                  new_var = (u8 *) s3;
                  *((s16 *) (((u8 *) s3) + 0x18)) = *((s16 *) (((u8 *) r) + 0x18));
                  *((f32 *) (((u8 *) s3) + 0x40)) = *((f32 *) (((u8 *) r) + 0x40));
                  *((f32 *) (new_var + 0x44)) = *((f32 *) (((u8 *) r) + 0x44));
                  *((f32 *) (new_var + 0x48)) = *((f32 *) (((u8 *) r) + 0x48));
                  *((f32 *) (((u8 *) s3) + 0x4C)) = *((f32 *) (((u8 *) r) + 0x4C));
                  *((f32 *) (((u8 *) q) + 0x24)) = (*((f32 *) (((u8 *) q) + 0x24))) + (D_00470018 * ((f32) (*((s32 *) (((u8 *) D_004707FC) + 0x48)))));
                  *((f32 *) (((u8 *) s3) + 0x24)) = (*((f32 *) (new_var + 0x24))) + (D_00470018 * ((f32) (*((s32 *) (((u8 *) D_004707FC) + 0x48)))));
                  pop_render_state_record();
                }
                else
                {
                  s3 = acquire_record(*((s32 *) (((u8 *) s4->records) + 0x40)), 0.0f);
                  spCC = acquire_record(*((s32 *) (((u8 *) s4->records) + 0xDC)), 0.0f);
                  *((s16 *) (((u8 *) s3) + 0x18)) = *((s16 *) (((u8 *) r) + 0x18));
                  *((f32 *) (((u8 *) s3) + 0x40)) = *((f32 *) (((u8 *) r) + 0x40));
                  *((f32 *) (((u8 *) s3) + 0x44)) = *((f32 *) (((u8 *) r) + 0x44));
                  *((f32 *) (((u8 *) s3) + 0x48)) = *((f32 *) (((u8 *) r) + 0x48));
                  *((f32 *) (((u8 *) s3) + 0x4C)) = *((f32 *) (((u8 *) r) + 0x4C));
                }
                enqueue_record(r, 1);
              }
              pop_render_state_record();
            }
          }
          i++;
          off += 4;
          tab++;
        }
        while (i < 0x30);
        apply_render_position_vector(pos.sample);
      }
    }
    spA0 += 8;
    t = spB0 + 1;
    spB0 = t;
  }
  while (t < 0xB);
  if (spCC && s3)
  {
    render_record_if_active(spCC);
    render_record_if_active(s3);
    enqueue_record(spCC, 1);
    enqueue_record(s3, 1);
  }
  pop_render_state_record();
}
