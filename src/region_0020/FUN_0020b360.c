#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_0020b360 (.L0020B5E0). */

M2C_UNK FUN_0013b2b0();
M2C_UNK FUN_0020ccf0();
void FUN_0020d290(void *out, const void *actor_record, s32 joint, f32 scale);
extern void FUN_0020d5c0(void *output, const void *source, const void *position, s32 mode);
s32 find_motion_factory_entry();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 D_00470570;
extern M2C_UNK D_0058A090[];

void FUN_0020b360(u8 *arg0)
{
  u8 *new_var2;
  long long new_var6[2];
  char motion_name[32] __attribute__((aligned(16)));
  long long new_var8[2];
  s16 temp_a0;
  s8 *new_var3;
  s16 temp_v1;
  s32 temp_a3;
  s32 temp_s3_3;
  u32 *temp_s0;
  u8 *temp_s0_2;
  unsigned int new_var4;
  unsigned long new_var5;
  u8 *temp_s0_3;
  u8 *temp_s1;
  u8 *temp_s2;
  u8 *temp_s3;
  u8 *temp_s3_2;
  u8 *temp_v0;
  f32 *new_var;
  temp_s2 = arg0 + 0x20;
  temp_s0 = (s32 *) (((s8 *) arg0) + 0x20);
  temp_a0 = *((s16 *) (((s8 *) arg0) + 0x3C));
  new_var2 = &(*D_0058A090);
  temp_a3 = (*temp_s0) * 0xC0;
  temp_s1 = new_var2 + temp_a3;
  temp_s0 = (unsigned char *) ((D_00470570 + ((*((s16 *) (((s8 *) arg0) + 0x1C))) * 0x2020)) + 0x830);
  new_var3 = ((s8 *) arg0) + 0x20;
  switch (temp_a0)
  {
    case 5:
      FUN_0020d290(temp_s1, temp_s0, (unsigned int) (*((s32 *) (((s8 *) temp_s2) + 0x10))), *((f32 *) (((s8 *) temp_s1) + 0x18)));
      temp_s3 = ((&(*(temp_s3_2 = D_0058A090))) + ((*((s32 *) new_var3)) * 0xC0)) + 0x50;
      save_vu_matrix_and_load_optional(temp_s3);
      /* VU0 macro code */
asm {
lqc2 vf31, 0(temp_s1)
sqc2 vf28, 0(temp_s3)
sqc2 vf29, 0x10(temp_s3)
sqc2 vf30, 0x20(temp_s3)
sqc2 vf31, 0x30(temp_s3)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
      block_7:

      break;

    case 10:
      FUN_0020d290(temp_s1, *((u8 **) (((s8 *) temp_s0) + 0x1354)), *((s32 *) (((s8 *) temp_s2) + 0x10)), *((f32 *) (((s8 *) temp_s1) + 0x18)));
      temp_s3_2 = ((&(*(temp_s0_2 = D_0058A090))) + ((*((s32 *) new_var3)) * 0xC0)) + 0x50;
      save_vu_matrix_and_load_optional(temp_s3_2);
      /* VU0 macro code */
asm {
lqc2 vf31, 0(temp_s1)
sqc2 vf28, 0(temp_s3_2)
sqc2 vf29, 0x10(temp_s3_2)
sqc2 vf30, 0x20(temp_s3_2)
sqc2 vf31, 0x30(temp_s3_2)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}

  }

  temp_v1 = *((s16 *) (((s8 *) temp_s2) + 0x1E));
  switch (temp_v1)
  {
    case 0:

    case 1:

    case 2:

    case 3:

    case 4:
      break;
      goto block_12;
      goto block_7;

    case 6:
      temp_v0 = &(*D_0058A090);
      FUN_0020d5c0(temp_s1 + 0x50, 0, temp_s1, 7);
      temp_s0_2 = (temp_v0 + ((*((s32 *) new_var3)) * 0xC0)) + 0x50;
      save_vu_matrix_and_load_optional(temp_s0_2);
      FUN_0013b2b0(temp_s1 + 0x30);
      /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_s0_2)
sqc2 vf29, 0x10(temp_s0_2)
sqc2 vf30, 0x20(temp_s0_2)
sqc2 vf31, 0x30(temp_s0_2)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
}
      block_12:
    /* VU0 macro code */
asm {
vmove.xyzw vf31, vf27
}

      break;

    case 5:
      FUN_0020ccf0((s16) (*((s32 *) (((s8 *) temp_s2) + 0x10))), motion_name);
      temp_s3_3 = find_motion_factory_entry(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + (0xB88 & 0xFFFFFFFFFFFFFFFFu))))) + 4)), motion_name);
      save_vu_matrix_and_load_optional(temp_s0);
      transform_vectors_with_vu_matrix((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0xB88)))) + 0x408))) + (temp_s3_3 << 6));
      temp_v0 = temp_s1 + 0x50;
      /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_v0)
sqc2 vf29, 0x10(temp_v0)
sqc2 vf30, 0x20(temp_v0)
sqc2 vf31, 0x30(temp_v0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
      temp_s0_3 = ((&(*(temp_s3 = D_0058A090))) + ((*((s32 *) new_var3)) * 0xC0)) + 0x50;
      save_vu_matrix_and_load_optional(temp_s0_3);
      FUN_0013b2b0(temp_s1 + 0x30);
      new_var2 = temp_s0_3;
      /* VU0 macro code */
asm {
sqc2 vf28, 0(new_var2)
sqc2 vf29, 0x10(new_var2)
sqc2 vf30, 0x20(new_var2)
sqc2 vf31, 0x30(new_var2)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
      temp_a3 += 0;

  }

}
