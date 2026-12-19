#include "m2c_prelude.h"
typedef struct Obj_00249F50_a0 Obj_00249F50_a0;
typedef struct Obj_00249F50_a0_8 Obj_00249F50_a0_8;
typedef struct Obj_00249F50_a0_C Obj_00249F50_a0_C;

/* 0x60 bytes; used by 3 functions; e.g. arg:00249F50:arg0, arg:0024A680:arg0, arg:0024AA00:arg0 */
struct Obj_00249F50_a0 {
    u8 pad_0[0x8];
    Obj_00249F50_a0_8 * unk_8; /* 0x8 */
    Obj_00249F50_a0_C * unk_C; /* 0xc */
    u8 pad_10[0x34];
    s32 unk_44; /* 0x44 */
    u8 pad_48[0xc];
    u8 *unk_54; /* 0x54 */
    u8 *unk_58; /* 0x58 */
    f32 unk_5C; /* 0x5c */
};
typedef char dbz_size_check_Obj_00249F50_a0[1 - 2 * (sizeof(Obj_00249F50_a0) != 0x60)];

/* 0x1354 bytes; used by 3 functions; e.g. arg:00249F50:arg0>0x8, arg:0024A680:arg0>0x8, arg:0024AA00:arg0>0x8 */
struct Obj_00249F50_a0_8 {
    u8 pad_0[0xb9c];
    s32 unk_B9C; /* 0xb9c */
    u8 pad_BA0[0x7b0];
    s32 unk_1350; /* 0x1350 */
};
typedef char dbz_size_check_Obj_00249F50_a0_8[1 - 2 * (sizeof(Obj_00249F50_a0_8) != 0x1354)];

/* 0x9a bytes; used by 3 functions; e.g. arg:00249F50:arg0>0xc, arg:0024A680:arg0>0xc, arg:0024AA00:arg0>0xc */
struct Obj_00249F50_a0_C {
    u8 pad_0[0x20];
    s16 unk_20; /* 0x20 */
    s16 unk_22; /* 0x22 */
    u8 pad_24[0xe];
    s16 unk_32; /* 0x32 */
    u8 pad_34[0x4];
    s16 unk_38; /* 0x38 */
    u8 pad_3A[0x20];
    s16 unk_5A; /* 0x5a */
    u8 pad_5C[0x4];
    s16 unk_60; /* 0x60 */
    u8 pad_62[0x4];
    s16 unk_66; /* 0x66 */
    u8 pad_68[0x4];
    s16 unk_6C; /* 0x6c */
    u8 pad_6E[0x22];
    s16 unk_90; /* 0x90 */
    u8 pad_92[0x6];
    s16 unk_98; /* 0x98 */
};
typedef char dbz_size_check_Obj_00249F50_a0_C[1 - 2 * (sizeof(Obj_00249F50_a0_C) != 0x9a)];


void FUN_00209c50(void);
void FUN_00209d70(const void *);
s32 FUN_0020ad30(s32, s32, s32);
u8 *FUN_0020ae80(s32, s32, s64);
u8 *FUN_0020b020(s32, s32, s32);
void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
void copy_vu_matrix_stack_top_or_load(const void *);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
extern u8 *D_00470570;

void FUN_00249f50(Obj_00249F50_a0 *arg0)
{
  u128 sp50;
  Obj_00249F50_a0_C *temp_s0;
  s8 *new_var2;
  s16 temp_v0;
  s32 temp_s3;
  u8 *temp_s2;
  u8 *temp_v0_2;
  u8 *temp_v0_3;
  temp_s0 = arg0->unk_C;
  temp_s3 = arg0->unk_8->unk_1350;
  temp_s2 = FUN_0020b020(temp_s3, temp_s0->unk_20, temp_s0->unk_22);
  set_resource_translation_context(temp_s2, FUN_0020ad30(temp_s3, temp_s0->unk_20, temp_s0->unk_22));
  temp_v0 = temp_s0->unk_6C;
  if (temp_v0 != 0)
  {
    temp_v0_2 = FUN_0020ae80(temp_s3, temp_s0->unk_66, (s16) (temp_v0 + 0));
    if (temp_v0_2 != 0)
    {
      set_descriptor_context_pointer(temp_v0_2);
    }
  }
  push_vu_register_state(0);
  temp_v0_3 = D_00470570 + 0x60;
  {
    /* VU0 macro code */
asm volatile {
lqc2 vf28, 0(temp_v0_3)
lqc2 vf29, 0x10(temp_v0_3)
lqc2 vf30, 0x20(temp_v0_3)
lqc2 vf31, 0x30(temp_v0_3)
}
    {
    u8 *vu_ptr0 = *(u8 **)(D_00470570 + 0x264);
    u8 *vu_ptr2 = (u8 *) (&sp50);
    u8 *vu_ptr1 = (u8 *) (&arg0->pad_10[0x10]);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(vu_ptr1)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr2)
}
    }
  }
  FUN_00209d70(&sp50);
  if (arg0->unk_54 != 0)
  {
    copy_vu_matrix_stack_top_or_load(0);
    {
      u8 *vu_ptr0 = (u8 *) (&arg0->pad_10[0x10]);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
    }
    dispatch_descriptor_record_phase_callbacks(arg0->unk_54);
  }
  if (arg0->unk_58 != 0)
  {
    copy_vu_matrix_stack_top_or_load(0);
    apply_quaternion_transform_to_vu_matrix(&arg0->pad_10[0x30], &arg0->pad_10[0x10]);
    dispatch_descriptor_record_phase_callbacks(arg0->unk_58);
  }
  pop_vu_register_states(1);
  FUN_00209c50();
}
