#include "m2c_prelude.h"

void FUN_00209850(s32, void *);
void FUN_00209a90(s32, s32);
void build_half_angle_quaternion(void *, void *, void *);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
s32 get_resource_header_entry(s32, s32);
void memset_001258f8(void *, s32, s32);
void normalize_xyz_copy_and_return_length(void *, void *);
u8 *register_priority_ordered_record(u32, void *, s32, void (*)(), void (*)());
extern s128 D_0044B5F0[];
extern M2C_UNK D_004697E8[];
extern s32 D_0051CD0C[];
extern void FUN_001f2150();
extern void FUN_001f22a0();

void FUN_001f4ad0(s32 arg0, s32 arg1, void *arg2, s32 arg3)
{
  struct Vec
  {
    s128 value;
  } sp90;
  struct Vec sp80;
  struct Vec sp70;
  s32 id = *D_0051CD0C;
  s32 saved3 = arg3;
  void *saved2 = arg2;
  s32 saved1 = arg1;
  u8 *obj;
  s32 entry;
  s32 rec;
  u8 *buf;
  if (arg2 || obj)
  {
    entry = get_resource_header_entry(id, 0x202);
    rec = 0;
  }
  else
  {
    entry = get_resource_header_entry(id, 0x202);
    rec = 0;
  }
  if (entry != 0)
  {
    rec = create_ordered_resource_record_with_children(entry, 0x02000001, 0);
  }
  if (rec != 0)
  {
    obj = register_priority_ordered_record(0x85000000, D_004697E8, 0, FUN_001f2150, FUN_001f22a0);
    *((s32 *) (obj + 0x20)) &= ~0x800;
    *((s32 *) (obj + 0x20)) |= 0x800;
    memset_001258f8(obj + 0x30, 0, 0x80);
    *((s32 *) (obj + 0x38)) = rec;
    buf = obj + 0x30;
    *((s32 *) (buf + 4)) = get_resource_header_entry(id, 0x280);
    *((s32 *) (buf + 0)) = saved3;
    FUN_00209a90(*((s32 *) (buf + 8)), saved1);
    sp70 = *((struct Vec *) D_0044B5F0);
    normalize_xyz_copy_and_return_length(&sp80, saved2);
    build_half_angle_quaternion(&sp90, &sp70, &sp80);
    FUN_00209850(*((s32 *) (buf + 8)), &sp90);
  }
}


