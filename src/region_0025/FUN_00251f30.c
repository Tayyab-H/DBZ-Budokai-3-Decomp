#include "m2c_prelude.h"
typedef struct Character4 Character4;
typedef struct Character4_1354 Character4_1354;
typedef struct Character4_17F4 Character4_17F4;
typedef struct Character7 Character7;
typedef struct Obj_00251A60_a0 Obj_00251A60_a0;
typedef struct Obj_00251A60_a0_C Obj_00251A60_a0_C;
typedef struct Obj_00251C20_a0 Obj_00251C20_a0;

/* 0x2014 bytes; used by 15 functions; e.g. arg:001BF730:arg0, arg:001C09A0:arg0, arg:001C2A00:arg0 */
struct Character4 {
    u8 pad_0[0xd0];
    s32 unk_D0; /* 0xd0 */
    s32 unk_D4; /* 0xd4 */
    s32 unk_D8; /* 0xd8 */
    s32 unk_DC; /* 0xdc */
    u8 pad_E0[0x60];
    s32 unk_140; /* 0x140 */
    u8 pad_144[0x9a0];
    s16 unk_AE4; /* 0xae4 */
    u8 pad_AE6[0x8a];
    s32 unk_B70; /* 0xb70 */
    s8 * unk_B74; /* 0xb74 */
    u8 pad_B78[0x24];
    s32 unk_B9C; /* 0xb9c */
    u8 pad_BA0[0x4];
    s32 unk_BA4; /* 0xba4 */
    u8 pad_BA8[0x8];
    s8 * unk_BB0; /* 0xbb0 */
    u8 pad_BB4[0xe8];
    s32 unk_C9C; /* 0xc9c */
    u8 pad_CA0[0xc];
    s16 unk_CAC; /* 0xcac */
    u8 pad_CAE[0x6];
    s16 unk_CB4; /* 0xcb4 */
    s16 unk_CB6; /* 0xcb6 */
    u8 pad_CB8[0x5];
    s8 unk_CBD; /* 0xcbd */
    u8 pad_CBE[0x692];
    s32 unk_1350; /* 0x1350 */
    Character4_1354 * unk_1354; /* 0x1354 */
    u8 pad_1358[0x4c];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0x2];
    s32 unk_13A8; /* 0x13a8 */
    s32 unk_13AC; /* 0x13ac */
    s32 unk_13B0; /* 0x13b0 */
    s32 unk_13B4; /* 0x13b4 */
    s32 unk_13B8; /* 0x13b8 */
    u8 pad_13BC[0x3c4];
    f32 unk_1780; /* 0x1780 */
    f32 unk_1784; /* 0x1784 */
    f32 unk_1788; /* 0x1788 */
    u8 pad_178C[0x20];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0x10];
    s32 unk_17C0; /* 0x17c0 */
    u8 pad_17C4[0xc];
    f32 unk_17D0; /* 0x17d0 */
    f32 unk_17D4; /* 0x17d4 */
    u8 pad_17D8[0x18];
    Character7 * unk_17F0; /* 0x17f0 */
    Character4_17F4 * unk_17F4; /* 0x17f4 */
    s16 unk_17F8; /* 0x17f8 */
    s16 unk_17FA; /* 0x17fa */
    u16 unk_17FC; /* 0x17fc */
    u8 pad_17FE[0x2];
    f32 unk_1800; /* 0x1800 */
    f32 unk_1804; /* 0x1804 */
    u8 pad_1808[0x4];
    f32 unk_180C; /* 0x180c */
    f32 unk_1810; /* 0x1810 */
    f32 unk_1814; /* 0x1814 */
    u8 pad_1818[0x6];
    s16 unk_181E; /* 0x181e */
    u8 pad_1820[0x8];
    f32 unk_1828; /* 0x1828 */
    u8 pad_182C[0x8];
    s32 unk_1834; /* 0x1834 */
    s32 unk_1838; /* 0x1838 */
    s8 unk_183C; /* 0x183c */
    u8 pad_183D[0x2];
    s8 unk_183F; /* 0x183f */
    s32 unk_1840; /* 0x1840 */
    u8 pad_1844[0x1c];
    s32 unk_1860; /* 0x1860 */
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0xfc];
    s8 unk_1964; /* 0x1964 */
    s8 unk_1965; /* 0x1965 */
    u8 pad_1966[0xda];
    f32 unk_1A40; /* 0x1a40 */
    u8 pad_1A44[0x8];
    s32 unk_1A4C; /* 0x1a4c */
    s32 unk_1A50; /* 0x1a50 */
    u8 pad_1A54[0x50];
    s32 unk_1AA4; /* 0x1aa4 */
    u8 pad_1AA8[0x248];
    s32 unk_1CF0; /* 0x1cf0 */
    u8 pad_1CF4[0x4];
    s8 * unk_1CF8; /* 0x1cf8 */
    s32 unk_1CFC; /* 0x1cfc */
    u8 pad_1D00[0xb8];
    s32 unk_1DB8; /* 0x1db8 */
    u8 pad_1DBC[0x23c];
    s8 unk_1FF8; /* 0x1ff8 */
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x1];
    s8 unk_1FFB; /* 0x1ffb */
    u8 pad_1FFC[0x1];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x6];
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0x1];
    s8 unk_2006; /* 0x2006 */
    u8 pad_2007[0x1];
    s8 unk_2008; /* 0x2008 */
    u8 pad_2009[0xa];
    s8 unk_2013; /* 0x2013 */
};
typedef char dbz_size_check_Character4[1 - 2 * (sizeof(Character4) != 0x2014)];

/* 0x1760 bytes; used by 4 functions; e.g. arg:001C4250:arg0>0x1354, arg:001DC080:arg0>0x1354, arg:001E8D90:arg0>0x1354 */
struct Character4_1354 {
    u8 pad_0[0xb9c];
    s32 unk_B9C; /* 0xb9c */
    u8 pad_BA0[0x10e];
    s16 unk_CAE; /* 0xcae */
    u8 pad_CB0[0x6a0];
    s32 unk_1350; /* 0x1350 */
    u8 pad_1354[0x408];
    s32 unk_175C; /* 0x175c */
};
typedef char dbz_size_check_Character4_1354[1 - 2 * (sizeof(Character4_1354) != 0x1760)];

/* 0xd0 bytes; used by 4 functions; e.g. arg:00251A60:arg0, arg:00251C20:arg0>0xc, arg:00251DA0:arg0>0xc */
struct Obj_00251A60_a0 {
    u8 pad_0[0x4];
    s16 unk_4; /* 0x4 */
    u8 pad_6[0x2];
    s8 * unk_8; /* 0x8 */
    Obj_00251A60_a0_C * unk_C; /* 0xc */
    s16 unk_10; /* 0x10 */
    u8 pad_12[0x1a];
    s32 unk_2C; /* 0x2c */
    u8 pad_30[0x40];
    s16 unk_70; /* 0x70 */
    s16 unk_72; /* 0x72 */
    s16 unk_74; /* 0x74 */
    s16 unk_76; /* 0x76 */
    s16 unk_78; /* 0x78 */
    s16 unk_7A; /* 0x7a */
    s16 unk_7C; /* 0x7c */
    s16 unk_7E; /* 0x7e */
    u8 pad_80[0x2];
    s16 unk_82; /* 0x82 */
    s16 unk_84; /* 0x84 */
    s16 unk_86; /* 0x86 */
    s32 unk_88; /* 0x88 */
    s16 unk_8C; /* 0x8c */
    s16 unk_8E; /* 0x8e */
    s16 unk_90; /* 0x90 */
    s16 unk_92; /* 0x92 */
    s16 unk_94; /* 0x94 */
    s16 unk_96; /* 0x96 */
    s16 unk_98; /* 0x98 */
    s16 unk_9A; /* 0x9a */
    s16 unk_9C; /* 0x9c */
    s16 unk_9E; /* 0x9e */
    s16 unk_A0; /* 0xa0 */
    s16 unk_A2; /* 0xa2 */
    s32 unk_A4; /* 0xa4 */
    s32 unk_A8; /* 0xa8 */
    u8 pad_AC[0x20];
    f32 unk_CC; /* 0xcc */
};
typedef char dbz_size_check_Obj_00251A60_a0[1 - 2 * (sizeof(Obj_00251A60_a0) != 0xd0)];

/* 0xe8 bytes; used by 1 functions; e.g. arg:00251A60:arg0>0xc */
struct Obj_00251A60_a0_C {
    u8 pad_0[0x2c];
    s32 unk_2C; /* 0x2c */
    u8 pad_30[0x7c];
    s16 unk_AC; /* 0xac */
    s16 unk_AE; /* 0xae */
    s16 unk_B0; /* 0xb0 */
    s16 unk_B2; /* 0xb2 */
    s16 unk_B4; /* 0xb4 */
    s16 unk_B6; /* 0xb6 */
    s16 unk_B8; /* 0xb8 */
    s16 unk_BA; /* 0xba */
    u8 pad_BC[0x2];
    s16 unk_BE; /* 0xbe */
    s16 unk_C0; /* 0xc0 */
    s16 unk_C2; /* 0xc2 */
    s32 unk_C4; /* 0xc4 */
    u8 pad_C8[0x1a];
    s16 unk_E2; /* 0xe2 */
    s32 unk_E4; /* 0xe4 */
};
typedef char dbz_size_check_Obj_00251A60_a0_C[1 - 2 * (sizeof(Obj_00251A60_a0_C) != 0xe8)];

/* 0x40 bytes; used by 3 functions; e.g. arg:00251C20:arg0, arg:00251DA0:arg0, arg:00251F30:arg0 */
struct Obj_00251C20_a0 {
    s32 unk_0; /* 0x0 */
    s16 unk_4; /* 0x4 */
    s16 unk_6; /* 0x6 */
    Character4 * unk_8; /* 0x8 */
    Obj_00251A60_a0 * unk_C; /* 0xc */
    u8 pad_10[0x14];
    f32 unk_24; /* 0x24 */
    u8 pad_28[0x18];
};
typedef char dbz_size_check_Obj_00251C20_a0[1 - 2 * (sizeof(Obj_00251C20_a0) != 0x40)];


M2C_UNK FUN_001e2630();
M2C_UNK FUN_00248910();
M2C_UNK FUN_002518b0();
M2C_UNK FUN_00251a60();
M2C_UNK FUN_00251c20();
M2C_UNK FUN_00251da0();
M2C_UNK configure_character_animation_event();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_0046FE54;

s32 FUN_00251f30(Obj_00251C20_a0 *arg0, u32 arg1, s32 arg2)
{
  Character4 *temp_s2;
  Character4_1354 *temp_s1;
  register Obj_00251A60_a0 *temp_a1;
  s16 temp_v1_2;
  int new_var3;
  s16 temp_v1_3;
  s16 temp_v1_4;
  s32 temp_a0;
  s32 temp_s2_2;
  Obj_00251C20_a0 *new_var4;
  s32 temp_v1;
  s32 var_s0;
  u8 *new_var2;
  Obj_00251A60_a0 *new_var;
  s64 var_v1;
  temp_s2 = arg0->unk_8;
  temp_s1 = temp_s2->unk_1354;
  var_s0 = 1;
  switch (arg1)
  {
    case 0:
      var_s0 = 2;
      if ((*((s16 *) (((s8 *) D_0046FE54) + 0x60))) & 0x80)
    {
      arg0->unk_0 = 0x42000000;
      *((s16 *) (((s8 *) D_0046FE54) + 0x60)) &= ~0x80;
      *((s16 *) (((s8 *) D_0046FE54) + 0x60)) |= 0x20;
      new_var2 = D_0046FE54;
      *((s16 *) (((s8 *) D_0046FE54) + 0x64)) = (s16) temp_s2->unk_1350;
      FUN_002518b0(arg0);
      temp_a0 = *((s32 *) (((s8 *) D_0046FE54) + 0x5C));
      if (temp_a0 != 0)
      {
        set_record_word_0x38_to_minus_one(temp_a0);
        *((s32 *) (((s8 *) D_0046FE54) + 0x5C)) = 0;
      }
    }
      if (arg0->unk_C->unk_10 == 3)
    {
      temp_v1 = temp_s2->unk_B9C;
      if (temp_v1 == 0xA)
      {
        configure_character_animation_event(temp_s2, temp_s2->unk_1350 + 2, 0x2E);
      }
      else
      {
        if (temp_v1 == 0x1E)
        {
          configure_character_animation_event(temp_s2, temp_s2->unk_1350 + 2, 0x30);
        }
      }
    }
      if (arg0->unk_C->unk_10 == 0xC)
    {
      configure_character_animation_event(temp_s2, 1, 0x3B);
    }
      if (arg0->unk_C->unk_10 == 8)
    {
      {
        u8 *vu_ptr1 = (u8 *) (&arg0->pad_10[0x10]);
        u8 *vu_ptr0 = (u8 *) (&temp_s1->pad_0[0x7B0]);
        /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
      }
      FUN_00251da0(arg0);
    }
    else
    {
      FUN_00251da0(arg0);
    }
      if (arg0->unk_C->unk_10 != 0xC)
    {
      FUN_00251c20(arg0);
    }
      if ((arg0->unk_C->unk_10 == 2) && (temp_s2->unk_B9C == 0x2A))
    {
      FUN_001e2630(temp_s2);
    }
      arg0->unk_4 &= ~0x800;
      if (arg0->unk_C->unk_10 == 5)
    {
      arg0->unk_4 |= 0x2000;
    }
      break;

    case 1:
      temp_v1_2 = arg0->unk_C->unk_10;
      if (temp_v1_2 == 2)
    {
      if (temp_v1_2 != 0xD)
      {
        goto block_27;
      }
    }
    else
    {
      block_27:
      FUN_00251da0(arg0);

    }
      if (arg0->unk_C->unk_10 != 0xD)
    {
      arg0->unk_4 |= 0x2000;
      arg0->unk_4 &= ~0x1800;
    }
      break;

    case 2:
      if (arg2 > 0)
    {
      arg0->unk_6 -= (s16) (((s32) arg2) / 2);
    }
      var_s0 = 0;
      break;

    case 3:
      temp_v1_3 = arg0->unk_C->unk_10;
      if (temp_v1_3 == 2)
    {
      if (temp_v1_3 != 0xD)
      {
        goto block_39;
      }
    }
    else
    {
      block_39:
      FUN_00251da0(arg0);

    }
      if (arg0->unk_C->unk_10 != 0xD)
    {
      arg0->unk_4 |= 0x2000;
      arg0->unk_4 &= ~0x1800;
    }
      break;

    case 4:
      temp_a1 = arg0->unk_C;
      temp_v1_4 = temp_a1->unk_10;
      switch (temp_v1_4)
    {
      case 2:

      case 13:

      case 7:
        break;

      case 5:
        FUN_00251a60(arg0);
        if (temp_s2->unk_B9C == 0x2A)
      {
        configure_character_animation_event(temp_s2, temp_s2->unk_1350 + 2, 0x2C);
      }
        break;

      case 12:
        arg0->unk_24 += 4.5f;
        FUN_00251a60(arg0);
        break;

      case 8:
        arg0->unk_24 += 1.5f * temp_a1->unk_CC;
        FUN_00251a60(arg0);
        break;

      default:
        FUN_00251a60(arg0);
        break;

    }

      arg0->unk_4 |= 0x2000;
      arg0->unk_4 &= ~0x1800;
      break;

    case 5:
      FUN_002518b0(arg0);
      var_s0 = 0;
      break;

    case 6:
      temp_s2_2 = temp_s1->unk_1350;
      if (temp_s1->unk_B9C == 0x20)
    {
      FUN_00248910(0xF, temp_s1);
      configure_character_animation_event((Character4 *) temp_s1, temp_s2_2 + 2, 0x34);
    }
      arg0->unk_4 |= 0x2000;
      arg0->unk_4 &= ~0x1800;
      break;

  }

  return var_s0;
}



