#include "m2c_prelude.h"
extern char D_005C4150[];
extern char D_005116E0[];
void FUN_002bfee0(int, int, int);
void FUN_002bd6b0(void *, int);
typedef struct {
    s8 a, b, c, d;
    u8 e;
    s8 f, g, h, i, j, k, l;
    int m, n;
    void *p;
    int q[7];
} Params;
typedef struct {
    char padding[0xB60];
    s8 a, b, c, d;
    u8 e;
    s8 f, g, h, i, j, k, l;
    int m;
    s16 unused;
    s16 q[7];
} Source;
void FUN_003074c0(void) {
    Source *s = (Source *)D_005C4150;
    Params p;
    p.a = s->a;
    p.b = s->a;
    p.c = s->b;
    p.d = 0;
    p.e = s->e;
    p.f = s->f;
    p.g = s->g;
    p.h = s->h;
    p.i = s->i;
    p.j = s->j;
    p.k = s->k;
    p.l = s->l;
    p.m = s->m;
    p.p = D_005116E0;
    p.n = 0;
    p.q[0] = s->q[0];
    p.q[1] = s->q[1];
    p.q[2] = s->q[2];
    p.q[3] = s->q[3];
    p.q[4] = s->q[4];
    p.q[5] = s->q[5];
    p.q[6] = s->q[6];
    FUN_002bfee0(p.b, p.d, 1);
    FUN_002bd6b0(&p, 1);
}
