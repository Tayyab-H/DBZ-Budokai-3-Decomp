#include "m2c_prelude.h"
typedef struct Obj_0021C080_a0 Obj_0021C080_a0;
typedef struct Obj_0021C080_a0_28 Obj_0021C080_a0_28;
typedef struct Obj_0021C080_a0_28_30 Obj_0021C080_a0_28_30;
typedef struct Obj_0021C080_a0_2C Obj_0021C080_a0_2C;
typedef struct Obj_0021C080_a0_2C_30 Obj_0021C080_a0_2C_30;
typedef struct Obj_0021C080_a0_30 Obj_0021C080_a0_30;
typedef struct Obj_0021C080_a1 Obj_0021C080_a1;

/* 0x34 bytes; used by 2 functions; e.g. arg:0021C080:arg0, arg:0023AB60:arg1[0x4]>0x30 */
struct Obj_0021C080_a0 {
    u8 pad_0[0x28];
    Obj_0021C080_a0_28 * unk_28; /* 0x28 */
    Obj_0021C080_a0_2C * unk_2C; /* 0x2c */
    Obj_0021C080_a0_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_0021C080_a0[1 - 2 * (sizeof(Obj_0021C080_a0) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0021C080:arg0>0x28 */
struct Obj_0021C080_a0_28 {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
    Obj_0021C080_a0_28_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_0021C080_a0_28[1 - 2 * (sizeof(Obj_0021C080_a0_28) != 0x34)];

/* 0x60 bytes; used by 1 functions; e.g. arg:0021C080:arg0>0x28>0x30 */
struct Obj_0021C080_a0_28_30 {
    u8 pad_0[0x8];
    s32 unk_8; /* 0x8 */
    u8 pad_C[0x44];
    float unk_50; /* 0x50 */
    float unk_54; /* 0x54 */
    float unk_58; /* 0x58 */
    float unk_5C; /* 0x5c */
};
typedef char dbz_size_check_Obj_0021C080_a0_28_30[1 - 2 * (sizeof(Obj_0021C080_a0_28_30) != 0x60)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0021C080:arg0>0x2c */
struct Obj_0021C080_a0_2C {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
    Obj_0021C080_a0_2C_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_0021C080_a0_2C[1 - 2 * (sizeof(Obj_0021C080_a0_2C) != 0x34)];

/* 0x60 bytes; used by 1 functions; e.g. arg:0021C080:arg0>0x2c>0x30 */
struct Obj_0021C080_a0_2C_30 {
    u8 pad_0[0x8];
    s32 unk_8; /* 0x8 */
    u8 pad_C[0x44];
    float unk_50; /* 0x50 */
    float unk_54; /* 0x54 */
    float unk_58; /* 0x58 */
    float unk_5C; /* 0x5c */
};
typedef char dbz_size_check_Obj_0021C080_a0_2C_30[1 - 2 * (sizeof(Obj_0021C080_a0_2C_30) != 0x60)];

/* 0x60 bytes; used by 2 functions; e.g. arg:0021C080:arg0>0x30, arg:0023AB60:arg1[0x4]>0x30>0x30 */
struct Obj_0021C080_a0_30 {
    u8 pad_0[0x8];
    s32 unk_8; /* 0x8 */
    u8 pad_C[0x10];
    u8 unk_1C; /* 0x1c */
    u8 unk_1D; /* 0x1d */
    u8 unk_1E; /* 0x1e */
    u8 unk_1F; /* 0x1f */
    u8 pad_20[0x4];
    s32 unk_24; /* 0x24 */
    u8 pad_28[0x28];
    float unk_50; /* 0x50 */
    float unk_54; /* 0x54 */
    float unk_58; /* 0x58 */
    float unk_5C; /* 0x5c */
};
typedef char dbz_size_check_Obj_0021C080_a0_30[1 - 2 * (sizeof(Obj_0021C080_a0_30) != 0x60)];

/* 0x18 bytes; used by 1 functions; e.g. arg:0021C080:arg1 */
struct Obj_0021C080_a1 {
    float unk_0; /* 0x0 */
    float unk_4; /* 0x4 */
    float unk_8; /* 0x8 */
    float unk_C; /* 0xc */
    u8 unk_10; /* 0x10 */
    u8 unk_11; /* 0x11 */
    u8 unk_12; /* 0x12 */
    u8 unk_13; /* 0x13 */
    s32 unk_14; /* 0x14 */
};
typedef char dbz_size_check_Obj_0021C080_a1[1 - 2 * (sizeof(Obj_0021C080_a1) != 0x18)];


M2C_UNK FUN_0021c250();
M2C_UNK func_21C080();

void FUN_0021c080(Obj_0021C080_a0 *arg0, Obj_0021C080_a1 *arg1, s32 arg2)
{
  Obj_0021C080_a0_28 *temp_s3;
  Obj_0021C080_a0_28_30 *temp_s6;
  Obj_0021C080_a0_2C_30 *temp_s6_2;
  Obj_0021C080_a0_2C *temp_s2;
  Obj_0021C080_a0_30 *temp_a0;
  Obj_0021C080_a0_28 *new_var;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  u16 temp_s3_2;
  s16 temp_s4;
  s32 temp_s5;
  temp_s5 = arg2 & 4;
  temp_a0 = arg0->unk_30;
  temp_a0->unk_50 = arg1->unk_0;
  temp_a0->unk_54 = arg1->unk_4;
  temp_a0->unk_58 = arg1->unk_8;
  if (temp_s5 != 0)
  {
    temp_a0->unk_5C = arg1->unk_C;
  }
  temp_s4 = arg2 & 2;
  temp_a0->unk_1C = arg1->unk_10;
  temp_a0->unk_1D = arg1->unk_11;
  temp_a0->unk_1E = arg1->unk_12;
  temp_a0->unk_1F = arg1->unk_13;
  temp_a0->unk_8 = arg1->unk_14;
  if ((arg2 & 2) != 0)
  {
    new_var = arg0->unk_28;
    temp_s3 = new_var;
    if (temp_s3 != ((void *) 0))
    {
      temp_s6 = temp_s3->unk_30;
      temp_s6->unk_50 = arg1->unk_0;
      temp_s6->unk_54 = arg1->unk_4;
      temp_s6->unk_58 = arg1->unk_8;
      if (temp_s5 != 0)
      {
        temp_s6->unk_5C = arg1->unk_C;
      }
      FUN_0021c250(&temp_s6->pad_C[0x10], &arg1->unk_10);
      temp_s6->unk_8 = arg1->unk_14;
      if ((arg2 & 2) != 0)
      {
        temp_a0_2 = temp_s3->unk_28;
        if (temp_a0_2 != 0)
        {
          func_21C080(temp_a0_2, arg1, arg2);
        }
      }
      if (arg2 & 1)
      {
        temp_a0_3 = temp_s3->unk_2C;
        if (temp_a0_3 != 0)
        {
          func_21C080(temp_a0_3, arg1, arg2);
        }
      }
    }
  }
  temp_s3_2 = arg2 & 1;
  if (temp_s3_2 != 0)
  {
    temp_s2 = arg0->unk_2C;
    if (temp_s2 != ((void *) 0))
    {
      temp_s6_2 = temp_s2->unk_30;
      temp_s6_2->unk_50 = arg1->unk_0;
      temp_s6_2->unk_54 = arg1->unk_4;
      temp_s6_2->unk_58 = arg1->unk_8;
      if (temp_s5 != 0)
      {
        temp_s6_2->unk_5C = arg1->unk_C;
      }
      FUN_0021c250(&temp_s6_2->pad_C[0x10], &arg1->unk_10);
      temp_s6_2->unk_8 = arg1->unk_14;
      if ((arg2 & 2) != 0)
      {
        temp_a0_4 = temp_s2->unk_28;
        if (temp_a0_4 != 0)
        {
          func_21C080(temp_a0_4, arg1, arg2);
        }
      }
      if (temp_s3_2 != 0)
      {
        temp_a0_5 = temp_s2->unk_2C;
        if (temp_a0_5 != 0)
        {
          func_21C080(temp_a0_5, arg1, arg2);
        }
      }
    }
  }
}


