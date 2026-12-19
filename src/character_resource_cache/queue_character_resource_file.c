#include "m2c_prelude.h"
typedef struct CharacterLightTransformOwner CharacterLightTransformOwner;
typedef struct File File;
typedef struct File_50 File_50;
typedef struct File_C File_C;

/* 0xac bytes; used by 31 functions; e.g. arg:0025C800:arg0, arg:0025D450:arg0, arg:0025D4E0:arg0 */
struct File {
    s8 unk_0; /* 0x0 */
    s8 unk_1; /* 0x1 */
    s8 unk_2; /* 0x2 */
    u8 pad_3[0x1];
    s16 unk_4; /* 0x4 */
    s8 unk_6; /* 0x6 */
    u8 pad_7[0x1];
    s8 * unk_8; /* 0x8 */
    File_C * unk_C; /* 0xc */
    u8 pad_10[0x8];
    s32 unk_18; /* 0x18 */
    s32 unk_1C; /* 0x1c */
    u8 pad_20[0x1c];
    s32 unk_3C; /* 0x3c */
    File * unk_40; /* 0x40 */
    s32 unk_44; /* 0x44 */
    s32 unk_48; /* 0x48 */
    s32 unk_4C; /* 0x4c */
    File_50 * unk_50; /* 0x50 */
    CharacterLightTransformOwner * unk_54; /* 0x54 */
    File * unk_58; /* 0x58 */
    File * unk_5C; /* 0x5c */
    u8 pad_60[0x20];
    s8 * unk_80; /* 0x80 */
    u8 pad_84[0xc];
    s32 unk_90; /* 0x90 */
    s32 unk_94; /* 0x94 */
    s32 unk_98; /* 0x98 */
    s32 unk_9C; /* 0x9c */
    s32 unk_A0; /* 0xa0 */
    s32 unk_A4; /* 0xa4 */
    s8 * unk_A8; /* 0xa8 */
};
typedef char dbz_size_check_File[1 - 2 * (sizeof(File) != 0xac)];


File * queue_file_read_by_id();
M2C_UNK set_character_resource_file_mode();
extern s32 D_0047075C;
extern s32 D_004B41F0[];

File *queue_character_resource_file(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    File *temp_s0;
    s32 temp_s3;

    temp_s3 = D_0047075C;
    set_character_resource_file_mode(D_004B41F0[arg0]);
    temp_s0 = queue_file_read_by_id(arg1, arg2, arg3);
    set_character_resource_file_mode(temp_s3);
    return temp_s0;
}
