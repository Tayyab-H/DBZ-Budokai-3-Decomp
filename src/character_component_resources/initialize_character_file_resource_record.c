#include "m2c_prelude.h"
typedef struct CharacterFileResource_a0 CharacterFileResource_a0;
typedef struct CharacterFileResource_a0_28 CharacterFileResource_a0_28;
typedef struct CharacterFileResource_a1 CharacterFileResource_a1;
typedef struct Descriptor Descriptor;
typedef struct Descriptor_0 Descriptor_0;
typedef struct Obj_00253BA0_a0_8_8_8_e Obj_00253BA0_a0_8_8_8_e;
typedef struct Resource_a1 Resource_a1;
typedef struct Resource_a1_14 Resource_a1_14;
typedef struct Resource_a1_1C Resource_a1_1C;

/* 0x2c bytes; used by 1 functions; e.g. arg:001D0EA0:arg0 */
struct CharacterFileResource_a0 {
    Descriptor * unk_0; /* 0x0 */
    u8 pad_4[0x8];
    s32 unk_C; /* 0xc */
    CharacterFileResource_a1 * unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
    Resource_a1 * unk_18; /* 0x18 */
    s32 unk_1C; /* 0x1c */
    s32 unk_20; /* 0x20 */
    Resource_a1 * unk_24; /* 0x24 */
    CharacterFileResource_a0_28 * unk_28; /* 0x28 */
};
typedef char dbz_size_check_CharacterFileResource_a0[1 - 2 * (sizeof(CharacterFileResource_a0) != 0x2c)];

/* 0x54 bytes; used by 1 functions; e.g. arg:001D0EA0:arg0>0x28, arg:001D0EA0:arg0>0x28>0x40 */
struct CharacterFileResource_a0_28 {
    u8 pad_0[0x40];
    CharacterFileResource_a0_28 * unk_40; /* 0x40 */
    u8 pad_44[0xc];
    s32 unk_50; /* 0x50 */
};
typedef char dbz_size_check_CharacterFileResource_a0_28[1 - 2 * (sizeof(CharacterFileResource_a0_28) != 0x54)];

/* 0x8 bytes; used by 1 functions; e.g. arg:001D0EA0:arg1, arg:001D0EA0:arg0>0x10 */
struct CharacterFileResource_a1 {
    u8 pad_0[0x4];
    s32 unk_4; /* 0x4 */
};
typedef char dbz_size_check_CharacterFileResource_a1[1 - 2 * (sizeof(CharacterFileResource_a1) != 0x8)];

/* 0xc bytes; used by 6 functions; e.g. arg:0013BCF0:arg0, arg:0013E0A0:arg0, arg:00208D60:arg0 */
struct Descriptor {
    Descriptor_0 * unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
};
typedef char dbz_size_check_Descriptor[1 - 2 * (sizeof(Descriptor) != 0xc)];

/* 0x20 bytes; used by 27 functions; e.g. arg:0012E100:arg1, arg:0013C070:arg2, arg:001412D0:arg2 */
struct Resource_a1 {
    s8 unk_0; /* 0x0 */
    u8 pad_1[0x3];
    s32 unk_4; /* 0x4 */
    Obj_00253BA0_a0_8_8_8_e * unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    Resource_a1_14 * unk_14; /* 0x14 */
    s32 unk_18; /* 0x18 */
    Resource_a1_1C * unk_1C; /* 0x1c */
};
typedef char dbz_size_check_Resource_a1[1 - 2 * (sizeof(Resource_a1) != 0x20)];


M2C_UNK dispatch_registered_resource_format();
s32 find_motion_factory_entry();
Resource_a1 * get_resource_header_entry();
Descriptor * initialize_resource_descriptor();
M2C_UNK release_file_request();

void initialize_character_file_resource_record(CharacterFileResource_a0 *arg0, CharacterFileResource_a1 *arg1, s32 arg2) {
    CharacterFileResource_a0_28 *temp_s0;
    CharacterFileResource_a1 *temp_v1;
    Resource_a1 *temp_a0;

    if (arg0 != NULL) {
        arg0->unk_10 = arg1;
        arg0->unk_1C = arg2;
        temp_s0 = arg0->unk_28;
        if (temp_s0 != NULL) {
            arg0->unk_28 = temp_s0->unk_40;
            arg0->unk_20 = temp_s0->unk_40->unk_50;
            dispatch_registered_resource_format(arg0->unk_20);
            temp_s0->unk_40 = NULL;
            release_file_request(temp_s0, 0);
            arg0->unk_24 = get_resource_header_entry(arg0->unk_20, 0);
            dispatch_registered_resource_format((s32) arg0->unk_24);
            arg0->unk_18 = get_resource_header_entry(arg0->unk_20, 1);
            dispatch_registered_resource_format((s32) arg0->unk_18);
        }
        temp_a0 = arg0->unk_24;
        if (temp_a0 != NULL) {
            arg0->unk_0 = initialize_resource_descriptor(temp_a0, arg0->unk_0);
        }
        arg0->unk_14 = -1;
        temp_v1 = arg0->unk_10;
        if (temp_v1 != NULL) {
            arg0->unk_14 = find_motion_factory_entry(temp_v1->unk_4, arg0->unk_C);
        }
    }
}
