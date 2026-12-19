#include "m2c_prelude.h"

typedef struct S { f32 x, y, z, a, b, c; s32 handle; } S;
typedef struct O { u8 pad[0x2C]; S *s; } O;
typedef struct Data { u8 pad0[0x30]; f32 x, y, z; u8 pad1[0x20DC]; f32 a, b; u8 pad2[0x10]; f32 c; } Data;
extern void FUN_0020ddd0(s32 handle, Data *data);
s32 FUN_0025d8d0(void *arg0, O *arg1)
{
 Data data;
 s32 handle = arg1->s->handle;
 data.a = arg1->s->c;
 data.b = arg1->s->b;
 data.c = arg1->s->a;
 data.x = arg1->s->z;
 data.y = arg1->s->y;
 data.z = arg1->s->x;
 FUN_0020ddd0(handle, &data);
 return 1;
}
