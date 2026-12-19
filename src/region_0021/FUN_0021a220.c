#include "m2c_prelude.h"

void FUN_00209950(s32, void *, s32);
u8 *FUN_00215320(s32, s32);
s32 *FUN_00243dc0(s32);
void build_half_angle_quaternion(void *, void *, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
void memset_001258f8(void *, s32, s32);
void normalize_vector3_in_place(s32);
extern s128 D_0044F700[];
typedef struct { s32 f[4]; } __attribute__((aligned(16))) Q4;
extern void FUN_00212480();
extern void FUN_00212650();

void FUN_0021a220(u8 *arg0)
{
  s128 sp70;
  s128 sp60;
  u8 *s3;
  u8 *s2;
  u8 *s1;
  s32 *v;
  s32 s0;
  s3 = FUN_00215320(-1, 0x10);
  s2 = *((u8 **) (arg0 + 8));
  *(Q4 *)&sp70 = *(Q4 *)D_0044F700;
  if (s3 != 0)
  {
    *((void **) (s3 + 8)) = FUN_00212480;
    *((void **) (s3 + 0xC)) = FUN_00212650;
    s1 = s3 + 0x20;
    memset_001258f8(s1, 0, 0x50);
    s0 = *((s16 *) (arg0 + 0x16));
    v = FUN_00243dc0(*((s32 *) (s2 + 0x1350)));
    *((s32 *) (s3 + 0x10)) = create_ordered_resource_record_with_children(v[(v[2] + s0) + 5], 0x04000002, 0);
    if ((*((s32 *) (s3 + 0x10))) != 0)
    {
      {
        u8 *src = *((u8 **) arg0);
        u8 *dst = s1;
        /* VU0 macro code */
        asm {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
        }
      }
      normalize_vector3_in_place(*((s32 *) (arg0 + 4)));
      build_half_angle_quaternion(&sp60, &sp70, *((s32 *) (arg0 + 4)));
      FUN_00209950(*((s32 *) (s3 + 0x10)), &sp60, 0);
      s0 = *((s16 *) (arg0 + 0x14));
      v = FUN_00243dc0(*((s32 *) (s2 + 0x1350)));
      *((s32 *) (s1 + 0x20)) = v[(v[2] + s0) + 5];
      *((s32 *) (s1 + 0x28)) = (((*((s32 *) (s2 + 0x1350))) * 0x600) + 0x03004000) + ((*((s16 *) (arg0 + 0x14))) * 0x30);
    }
  }
}

