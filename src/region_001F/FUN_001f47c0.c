#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;

void FUN_00209b50(s32, Vec4 *, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
s32 get_resource_header_entry(s32, s32);
void memset_001258f8(void *, s32, s32);
f32 query_collision_height(s32, f32, f32);
u8 *register_priority_ordered_record(s32, void *, s32, void *, void *);
extern s32 D_004697C8[];
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern void FUN_001f2150();
extern void FUN_001f22a0();

void FUN_001f47c0(s32 arg0, Vec4 *pos, s32 arg2, s32 flags)
{
  s32 res = *D_0051CD0C;
  s32 id;
  s32 e;
  s32 rec;
  Vec4 v;
  u8 *o;

  id = 0x9;
  if (flags & 4)
    id += 0x100;
  rec = 0;
  id += *D_0051CD20 << 7;
  e = get_resource_header_entry(res, id);
  if (e != 0)
    rec = create_ordered_resource_record_with_children(e, 0x02000001, 0);
  if (rec != 0)
  {
    u8 *src = (u8 *)pos;
    u8 *dst = (u8 *)&v;
    /* VU0 macro code */
    asm {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
    }
    v.y = query_collision_height(0, v.x, v.z);
    FUN_00209b50(rec, &v, 0);
    o = register_priority_ordered_record(0x85000000, D_004697C8, 0, FUN_001f2150, FUN_001f22a0);
    *(s32 *)(o + 0x20) &= ~0x800;
    *(s32 *)(o + 0x20) |= 0x800;
    memset_001258f8(o + 0x30, 0, 0x80);
    *(s32 *)(o + 0x38) = rec;
    { s32 *p = (s32 *)(o + 0x30);
    p[1] = get_resource_header_entry(res, 0x280);
    p[0] = flags & 2; }
  }
}
