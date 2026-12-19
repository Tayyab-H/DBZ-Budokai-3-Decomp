#include "m2c_prelude.h"

typedef struct {
    s32 flag;
    s32 value;
    f32 a, b, c, d, e;
    s32 zero;
    f32 f, g, h, one, i, j, k, l, m;
} Params;

typedef struct {
    f32 x[12];
    s32 value;
    f32 c;
    s32 dest;
} Data;

typedef struct {
    char pad[0x2c];
    Data *data;
} Object;

extern void FUN_0020aa20(s32, Params *);

s32 FUN_00260410(void *unused, Object *obj)
{
    Params p;
    s32 dest = obj->data->dest;
    p.c = obj->data->c;
    p.flag = 1;
    p.value = obj->data->value;
    p.a = obj->data->x[11];
    p.b = obj->data->x[10];
    p.d = obj->data->x[9];
    p.e = obj->data->x[8];
    p.f = obj->data->x[7];
    p.g = obj->data->x[6];
    p.h = obj->data->x[5];
    p.one = 1.0f;
    p.i = obj->data->x[4];
    p.j = obj->data->x[3];
    p.k = obj->data->x[2];
    p.l = obj->data->x[1];
    p.m = obj->data->x[0];
    p.zero = 0;
    FUN_0020aa20(dest, &p);
    return 1;
}
