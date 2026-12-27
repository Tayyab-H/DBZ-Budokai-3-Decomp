#include "m2c_prelude.h"
typedef union {u128 quad; f32 f[4];} Vec;
typedef struct {u8 red,green,blue,alpha;} Channels;
typedef union {Channels channels; f32 word;} PackedColor;
typedef struct {Vec position,color; PackedColor tint; u8 opaque24[12]; f32 position_x,position_y,rect_x,rect_y,rotation;} RenderState;
extern RenderState *D_004706CC;
static inline s32 saturating_color_sum(s32 base,s32 delta) { s32 sum=delta+base; if(sum>255) return 255; return sum; }
static inline s32 saturating_color_sum_other(u8 base,u8 delta) {s32 sum=delta+base; if(sum>255) return 255; return sum;}
void update_render_state_record(const RenderState *input)
{
    RenderState *state=D_004706CC;
    PackedColor final,base,addition;
    Vec *out=&state->color;
    const Vec *in=&input->color;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(out)
        lqc2 vf2,0(in)
        vmul.xyzw vf1,vf1,vf2
        sqc2 vf1,0(out)
    }
    {addition.channels=input->tint.channels; base.channels=state->tint.channels;}
    base.channels.red=saturating_color_sum(addition.channels.red,base.channels.red);
    base.channels.green=saturating_color_sum_other(addition.channels.green,base.channels.green);
    base.channels.blue=saturating_color_sum_other(addition.channels.blue,base.channels.blue);
    base.channels.alpha=saturating_color_sum_other(addition.channels.alpha,base.channels.alpha);
    {const f32 *word=&base.word; f32 *result=&final.word; *result=*word;}
    state->tint.channels.red=final.channels.red;
    state->tint.channels.green=final.channels.green;
    state->tint.channels.blue=final.channels.blue;
    state->tint.channels.alpha=final.channels.alpha;
    state->position.f[0]+=state->position_x*input->position.f[0];
    state->position.f[1]+=state->position_y*input->position.f[1];
    state->position_x=input->position_x*state->position_x;
    state->position_y=input->position_y*state->position_y;
    state->rect_x=input->rect_x*state->rect_x;
    state->rect_y=input->rect_y*state->rect_y;
    state->rotation+=input->rotation;
}


