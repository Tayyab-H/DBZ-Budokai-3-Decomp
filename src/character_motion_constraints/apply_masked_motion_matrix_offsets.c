#include "m2c_prelude.h"

void rotate_loaded_vu_matrix_about_y(s32);
void save_vu_matrix_and_load_optional(const void *);

void apply_masked_motion_matrix_offsets(void *constraint_state, u32 selection_mask)
{
  u8 *arg0 = constraint_state;
  s32 arg1 = (s32)selection_mask;
  u8 *s3 = *((u8 **) (arg0 + 0x568));
  u8 *s2 = *((u8 **) (arg0 + 0x538));
  const s16 *s1 = *((const s16 **) (arg0 + 0x53C));
  s32 s0;
  u8 *temp_v0;
  s32 loaded;
  save_vu_matrix_and_load_optional(0);
  s0 = 0;
  while ((arg1 != 0) && (s0 < 0x16))
  {
    if (arg1 & 1)
    {
      loaded = s1[s0];
      temp_v0 = *(u8 **)(s2+0x408) + (loaded * 64);
      /* VU0 macro code */
asm {
lqc2 vf28, 0(temp_v0)
lqc2 vf29, 0x10(temp_v0)
lqc2 vf30, 0x20(temp_v0)
lqc2 vf31, 0x30(temp_v0)
}
      rotate_loaded_vu_matrix_about_y(*((s32 *) (s3 + 0x17A4)));
      {
        u8 *vu_ptr0 = (u8 *) (arg0 + (s0 * 0x10));
        /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(vu_ptr0)
}
      }
      {
        u8 *vu_ptr0 = (u8 *) (arg0 + (s0 * 0x10));
        u8 *vu_ptr1 = (u8 *) (s3 + 0x40);
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(vu_ptr1)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr0)
}
      }
    }
    s0 += 1;
    arg1 = arg1 >> 1;
  }

  /* VU0 macro code */
asm {
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
}


