#include "m2c_prelude.h"
typedef union { s128 q; f32 v[4]; } FadeVector;
typedef struct { FadeVector v[2]; } FadeOrigins;
typedef struct { FadeVector v[3]; } FadeColors;
typedef struct { s32 v[3]; } FadeWords;
typedef struct { u8 pad[0xe60]; const void *resource; } FadeOwner;
extern FadeOrigins D_00452A80;
extern FadeColors D_00452AA0;
extern FadeWords D_00452AD0, D_00452AE0;
extern FadeOwner *D_0046FDFC;
extern s32 D_00470238;
extern void set_resource_translation_context(const void *,s32);
extern void FUN_00136870(s32,s32,f32 *,s32,u64,u64);
extern void append_render_packet_record(s32,s32);
extern void append_vu_render_record(const void *,const void *);
extern void flush_render_packet_batch(void);

void FUN_002560a0(s32 unused, s32 flags, s32 index, f32 width)
{
    FadeWords packed_color;
    FadeOrigins origins;
    FadeWords packed_alpha;
    FadeColors colors;
    FadeVector p;
    FadeVector uv;
    FadeOwner *owner = D_0046FDFC;
    s32 packet = 0x40008934;
    origins = D_00452A80;
    colors = D_00452AA0;
    packed_color = D_00452AD0;
    packed_alpha = D_00452AE0;
    {FadeVector *pv=&p;
    /* VU0 macro code */
    asm volatile {
        sqc2 vf0,0(pv)
    }}
    {FadeVector *tv=&uv;
    /* VU0 macro code */
    asm volatile {
        sqc2 vf0,0(tv)
    }}
    {uv.v[2]=1.0f;if (!(2 >= index)) index=2;}
    D_00470238 = 0;
    set_resource_translation_context(owner->resource,0x04000000);
    FUN_00136870(2,packet,colors.v[index].v,14,0x44,0);
    append_render_packet_record(packed_color.v[index],packed_alpha.v[index]);
    if (flags & 1) {
        f32 x = origins.v[1].v[0];
        f32 y = origins.v[1].v[1];
        f32 u = 1.0f + width;
        uv.v[1] = 0.5f;
        p.v[0] = (x -= width);
        p.v[1] = y;
        uv.v[0] = u;
        append_vu_render_record(&p,&uv);
        {f32 delta=9.0f;f32 x=p.v[0];f32 y=p.v[1];
          uv.v[1] = 15.5f;
          x += delta; y += delta;
          p.v[0] = x; p.v[1] = y; }
        append_vu_render_record(&p,&uv);
        {f32 x=9.0f+origins.v[1].v[0];uv.v[0]=1.0f;p.v[0]=x;}
        append_vu_render_record(&p,&uv);
        uv.v[1] = 0.5f;
        p.v[0] = origins.v[1].v[0];
        p.v[1] = origins.v[1].v[1];
        append_vu_render_record(&p,&uv);
    } else {
        uv.v[0] = 1.0f;
        uv.v[1] = 0.5f;
        p.v[0] = origins.v[0].v[0];
        p.v[1] = origins.v[0].v[1];
        append_vu_render_record(&p,&uv);
        {f32 delta=9.0f;f32 x=p.v[0];f32 y=p.v[1];
          uv.v[1] = 15.5f;
          x -= delta; y += delta;
          p.v[0] = x; p.v[1] = y; }
        append_vu_render_record(&p,&uv);
        p.v[0] += width;
        uv.v[0] += width;
        append_vu_render_record(&p,&uv);
        {f32 x=origins.v[0].v[0];f32 y=origins.v[0].v[1]; uv.v[1]=0.5f;x+=width;
        p.v[0] = x;p.v[1]=y;}
        append_vu_render_record(&p,&uv);
    }
    flush_render_packet_batch();
}

