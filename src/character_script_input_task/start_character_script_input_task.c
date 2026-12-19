#include "m2c_prelude.h"
typedef struct Character Character;
typedef struct Character_1354 Character_1354;
typedef struct Character_17A0 Character_17A0;
typedef struct Character_1CF4 Character_1CF4;
typedef struct Character_B88 Character_B88;
typedef struct File File;
typedef struct Obj_001C89A0_a0_1CF8_e Obj_001C89A0_a0_1CF8_e;

/* 0x2014 bytes; used by 54 functions; e.g. arg:001B1E80:arg0, arg:001C8050:arg0, arg:001C80E0:arg0 */
struct Character {
    u8 pad_0[0x8];
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s16 unk_14; /* 0x14 */
    s16 unk_16; /* 0x16 */
    s32 unk_18; /* 0x18 */
    u8 pad_1C[0x28];
    f32 unk_44; /* 0x44 */
    u8 pad_48[0x88];
    s32 unk_D0; /* 0xd0 */
    s32 unk_D4; /* 0xd4 */
    s32 unk_D8; /* 0xd8 */
    s32 unk_DC; /* 0xdc */
    u8 pad_E0[0x20];
    s32 unk_100; /* 0x100 */
    f32 unk_104; /* 0x104 */
    s32 unk_108; /* 0x108 */
    u8 pad_10C[0x18];
    s32 unk_124; /* 0x124 */
    u8 pad_128[0x528];
    s32 unk_650; /* 0x650 */
    u8 pad_654[0x4];
    s32 unk_658; /* 0x658 */
    u8 pad_65C[0x514];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x8];
    s32 unk_B7C; /* 0xb7c */
    u8 pad_B80[0x8];
    Character_B88 * unk_B88; /* 0xb88 */
    u8 pad_B8C[0x10];
    s32 unk_B9C; /* 0xb9c */
    u8 pad_BA0[0x4];
    s32 unk_BA4; /* 0xba4 */
    s32 unk_BA8; /* 0xba8 */
    u8 pad_BAC[0x4];
    s8 * unk_BB0; /* 0xbb0 */
    u8 pad_BB4[0xf8];
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    u8 pad_CB6[0x2];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0x540];
    s32 unk_11FC; /* 0x11fc */
    u8 pad_1200[0x150];
    s32 unk_1350; /* 0x1350 */
    Character_1354 * unk_1354; /* 0x1354 */
    u8 pad_1358[0x4c];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0x3ca];
    s32 unk_1770; /* 0x1770 */
    u8 pad_1774[0x2c];
    Character_17A0 * unk_17A0; /* 0x17a0 */
    s32 unk_17A4; /* 0x17a4 */
    s32 unk_17A8; /* 0x17a8 */
    u8 pad_17AC[0x24];
    f32 unk_17D0; /* 0x17d0 */
    u8 pad_17D4[0x10];
    f32 unk_17E4; /* 0x17e4 */
    u8 pad_17E8[0x4];
    s32 unk_17EC; /* 0x17ec */
    u8 pad_17F0[0x20];
    s32 unk_1810; /* 0x1810 */
    s32 unk_1814; /* 0x1814 */
    u8 pad_1818[0x4];
    s16 unk_181C; /* 0x181c */
    s16 unk_181E; /* 0x181e */
    u8 pad_1820[0x8];
    s32 unk_1828; /* 0x1828 */
    s32 unk_182C; /* 0x182c */
    u8 pad_1830[0x4];
    f32 unk_1834; /* 0x1834 */
    f32 unk_1838; /* 0x1838 */
    s8 unk_183C; /* 0x183c */
    u8 pad_183D[0x27];
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0x3c];
    f32 unk_18A4; /* 0x18a4 */
    u8 pad_18A8[0x1b0];
    s16 unk_1A58; /* 0x1a58 */
    s16 unk_1A5A; /* 0x1a5a */
    s16 unk_1A5C; /* 0x1a5c */
    u8 pad_1A5E[0x5e];
    s16 unk_1ABC; /* 0x1abc */
    u8 pad_1ABE[0xa];
    s8 * unk_1AC8; /* 0x1ac8 */
    u8 pad_1ACC[0x2];
    s16 unk_1ACE; /* 0x1ace */
    s16 unk_1AD0; /* 0x1ad0 */
    u8 pad_1AD2[0x4];
    s16 unk_1AD6; /* 0x1ad6 */
    s32 unk_1AD8; /* 0x1ad8 */
    s32 unk_1ADC; /* 0x1adc */
    u8 pad_1AE0[0x214];
    Character_1CF4 * unk_1CF4; /* 0x1cf4 */
    Obj_001C89A0_a0_1CF8_e * unk_1CF8; /* 0x1cf8 */
    s32 unk_1CFC; /* 0x1cfc */
    u8 pad_1D00[0xb4];
    u16 unk_1DB4; /* 0x1db4 */
    u8 pad_1DB6[0x142];
    File * unk_1EF8; /* 0x1ef8 */
    u8 pad_1EFC[0xfc];
    s8 unk_1FF8; /* 0x1ff8 */
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x3];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0xb];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Character[1 - 2 * (sizeof(Character) != 0x2014)];


M2C_UNK FUN_001abce0();
s8 * register_tcb(void *fn, s32 a1, s32 a2, s32 a3, u32 a4, void *a5);
extern s32 D_004694D0[];
M2C_UNK retire_tcb_record();
extern void dispatch_character_script_input_task();

void start_character_script_input_task(Character *arg0, s32 arg1, s32 arg2)
{
  s8 *temp_a0;
  s8 *temp_v1;
  temp_a0 = arg0->unk_1AC8;
  if (temp_a0 != ((void *) 0))
  {
    retire_tcb_record(temp_a0);
    arg0->unk_1AC8 = (void *) 0;
  }
  arg0->unk_1AD0 = 0;
  FUN_001abce0(&arg0->pad_1358[8]);
  arg0->unk_1ACE = 0;
  arg0->unk_1AD8 = 0;
  arg0->unk_1ADC = 0;
  arg0->unk_1AD0 = 1;
  arg0->unk_1AD6 = 0;
  arg0->unk_1AC8 = register_tcb(&dispatch_character_script_input_task, 0, 0x5080, 0x20, 0x40001000, D_004694D0);
  temp_v1 = arg0->unk_1AC8;
  *((Character **) (((s8 *) temp_v1) + 0x30)) = arg0;
  *((s32 *) (((s8 *) temp_v1) + 0x34)) = arg1;
  *((s32 *) (((s8 *) temp_v1) + 0x38)) = arg2;
  *((s32 *) (((s8 *) temp_v1) + 0x3C)) = 0;
}

