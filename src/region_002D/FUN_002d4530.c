/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2D2530.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#include "m2c_prelude.h"
typedef struct { f32 x,y,z,w; } Vec4;
typedef struct { u8 pad0[0x398]; f32 time; u8 pad39c[0x14]; Vec4 vector; } SceneState;
extern SceneState *D_00470934;
void FUN_002d4530(Vec4 *p, Vec4 *q) {
    SceneState *o=D_00470934;
    SceneState *scene;
    Vec4 *src;
    f32 clear;
    f32 fraction;
    float zero_x;
    f32 one;
    f32 t;
    Vec4 *output;
    f32 half;
    scene = o;
    src = &scene->vector;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(q)
    }
    one = 1.0f;
    output = p; clear=0.0f; zero_x = 0.0f;
    output->x = zero_x;
    p->y=0.0f;
    p->z=clear;
    p->w = one;
    t=scene->time;
    if (!(t < 30.0f)) {
        p->y=167.0f;
        p->x=-52.0f;
        q->w=clear;
    } else {
        half=15.0f;
        if (!(t<half)) {
            q->w=clear;
            fraction=(o->time-half)/half;
            p->y=167.0f*fraction; p->x=-52.0f*fraction;
        } else {
            q->w = one-t/half;
        }
    }
}

