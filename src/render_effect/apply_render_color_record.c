#include "m2c_prelude.h"
typedef union {u128 quad; f32 f[4];} Vec;
typedef struct {u8 r,g,b,a;} Channels;
typedef union {Channels channels; f32 word;} PackedColor;
typedef struct {Vec color; PackedColor tint;} ColorRecord;
typedef struct {Vec position,color; PackedColor tint;} RenderState;
extern RenderState *D_004706CC;
extern s32 *D_004706D0;
static inline s32 saturating_color_sum(s32 base,s32 delta) { s32 sum=delta+base; if(sum>255) return 255; return sum; }
static inline s32 saturating_color_sum_other(u8 base,u8 delta) { s32 sum=delta+base; if(sum>255) return 255; return sum; }
void apply_render_color_record(const ColorRecord *input)
{
    s32 flags=*D_004706D0;
    if (flags & 2) return;
    if (flags & 0x80) {
        Vec *out=&D_004706CC->color;
        const Vec *in=&input->color;
        Channels *dst;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(in)
            sqc2 vf1,0(out)
        }
        dst=&D_004706CC->tint.channels;
        dst->r=input->tint.channels.r;
        dst->g=input->tint.channels.g;
        dst->b=input->tint.channels.b;
        dst->a=input->tint.channels.a;
    } else {
        Vec *out=&D_004706CC->color;
        const Vec *in=&input->color;
        PackedColor final, base, addition;
        RenderState *state;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(out)
            lqc2 vf2,0(in)
            vmul.xyzw vf1,vf1,vf2
            sqc2 vf1,0(out)
        }
        {Channels *a=&addition.channels,*b=&base.channels; *a=input->tint.channels; *b=D_004706CC->tint.channels;}
        base.channels.r=saturating_color_sum(addition.channels.r,base.channels.r);
        base.channels.g=saturating_color_sum_other(addition.channels.g,base.channels.g);
        base.channels.b=saturating_color_sum_other(addition.channels.b,base.channels.b);
        base.channels.a=saturating_color_sum_other(addition.channels.a,base.channels.a);
        {const f32 *word=&base.word; f32 *result=&final.word; *result=*word;}
        state=D_004706CC;
        state->tint.channels.r=final.channels.r;
        state->tint.channels.g=final.channels.g;
        state->tint.channels.b=final.channels.b;
        state->tint.channels.a=final.channels.a;
    }
}



