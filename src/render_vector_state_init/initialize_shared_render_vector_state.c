#include "m2c_prelude.h"
typedef union {u128 alignment; f32 value[4];} DirectionVector;
typedef struct WeightedVecState {f32 unk_0,unk_4,unk_8,unk_C;} WeightedVecState;
extern DirectionVector D_00454280,D_00454290,D_004542A0;
extern f32 D_004542B0[],D_004542B4[],D_004542B8[],D_004542BC[];
extern const DirectionVector *D_004708C4;
extern s32 D_004708C0;
extern f32 D_004708C8,D_0046FD80,D_00470088;
extern s64 D_00470090;
extern s8 D_004703F4;
extern void normalize_vector3_in_place(f32 *);
extern void set_weighted_vec4_state(WeightedVecState *);
static inline void set_scalar(f32 value) {
    if(value<0.0f) {
        if(D_004703F4!=3)value=1.0f;
        else value=1.2f;
    }
    D_00470088=value;
}
static inline void set_direction(const f32 *source) {
    if(source!=0) {
        DirectionVector *out=&D_00454280;
        const f32 *in=source;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(in)
            sqc2 vf1,0(out)
        }
        normalize_vector3_in_place(D_00454280.value);
    } else { const f32 *pair=(const f32 *)D_004708C4; if(pair!=0) {
        const f32 *second=pair+4;
        DirectionVector *out=&D_00454280;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(second)
            lqc2 vf2,0(pair)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
        }
        normalize_vector3_in_place(D_00454280.value);
    } else {
        D_00454280.value[0]=0.0f;
        D_00454280.value[1]=0.0f;
        D_00454280.value[2]=-1.0f;
        D_00454280.value[3]=1.0f;
    }}
}
static inline void set_source(const f32 *source) {
    if(source!=0) {
        DirectionVector *out=&D_00454290;
        const f32 *in=source;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(in)
            sqc2 vf1,0(out)
        }
        normalize_vector3_in_place(D_00454290.value);
        return;
    }
    D_00454290.value[0]=0.0f;
    D_00454290.value[2]=0.0f;
    D_00454290.value[1]=-1.0f;
    D_00454290.value[3]=1.0f;
}
static inline void set_aux(const f32 *source) {
    if(source!=0) {
        DirectionVector *out=&D_004542A0;
        const f32 *in=source;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(in)
            sqc2 vf1,0(out)
        }
        return;
    }
    {DirectionVector *out=&D_004542A0;
     /* VU0 macro code */
     asm volatile {sqc2 vf0,0(out)}
    }
}
static inline void set_quad(const f32 *source) {
    if(source!=0) {
        *D_004542B0=source[0];
        *D_004542B4=source[1];
        *D_004542B8=source[2];
        *D_004542BC=source[3];
        return;
    }
    *D_004542B0=0.0f;
    *D_004542B4=0.0f;
    *D_004542BC=1.0f;
    *D_004542B8=0.0f;
}
void initialize_shared_render_vector_state(void) {
    D_004708C0=0;
    D_004708C0 &= ~1;
    set_scalar(-1.0f);
    D_004708C4=0;
    set_direction(0);
    set_source(0);
    D_004708C8=0.01f;
    set_aux(0);
    D_0046FD80=0.1f;
    set_quad(0);
    D_00470090=0x42;
    set_weighted_vec4_state(0);
}


