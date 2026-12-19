#include "m2c_prelude.h"

typedef struct {
    char pad0[0x10];
    s128 position;
    char pad20[0x20];
    s128 rotation;
    s16 a;
    volatile s16 b;
    s16 c, d, e;
    char pad5a[0x12];
    s32 value;
    char pad70[4];
    u32 flags;
    char pad78[0x14];
    s32 mode;
    s16 id;
    char pad92[2];
    s16 x, y, z;
    char pad9a[6];
    s16 w, t, u;
    char pada6[10];
} Shot;
typedef struct { s128 v; } Vec;
extern Vec D_0044F6F0[];
s16 FUN_0020f690(void);
void *memset_001258f8(void *, int, unsigned int);
void normalize_vector3_in_place(void *);
void build_half_angle_quaternion(void *, void *, void *);
void prepare_shot_resource_message(void *);
void dispatch_character_shot_resource_operation();

void dispatch_character_shot_resource_variant_4(void **arg0)
{
  Vec axis;
  void *new_var;
  Shot shot;
  Vec *axis_source;
  u8 *src;
  u8 *dst;
  s32 temp_v0;
  axis_source = D_0044F6F0;
  axis = *axis_source;
  memset_001258f8(&shot, 0, 0xB0);
  shot.c = 0;
  shot.a = 0x10;
  shot.b = 7;
  shot.d = 1;
  src = (u8 *) arg0[0];
  dst = (u8 *) (&shot.position);
  /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  temp_v0 = (s32)arg0[1];
  /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_v0)
vsub.xyz vf1, vf0, vf1
sqc2 vf1, 0(temp_v0)
}
  new_var = *(void * volatile *)&arg0[1];
  normalize_vector3_in_place(new_var);
  build_half_angle_quaternion(&shot.rotation, &axis, arg0[1]);
  shot.mode = 2;
  shot.x = 6;
  shot.t = 4;
  shot.y = 6;
  shot.u = 11;
  shot.z = 6;
  shot.e = 0;
  shot.w = 0;
  shot.flags |= 0x10;
  shot.id = FUN_0020f690();
  shot.value = (s32) arg0[2];
  prepare_shot_resource_message(&shot);
  dispatch_character_shot_resource_operation(*((s16 *) (((u8 *) (&shot)) + 0x52)), &shot);
}

