#include "m2c_prelude.h"
typedef struct CharacterAuxiliaryResource CharacterAuxiliaryResource;
typedef struct CharacterModelResource_a0 CharacterModelResource_a0;
typedef struct CharacterModelResource_a0_6C CharacterModelResource_a0_6C;
typedef struct Descriptor Descriptor;
typedef struct Descriptor_0 Descriptor_0;
typedef struct Obj_001F5FD0_ret_38_42C_e Obj_001F5FD0_ret_38_42C_e;
typedef struct Obj_00253BA0_a0_8_8_8_e Obj_00253BA0_a0_8_8_8_e;
typedef struct Resource Resource;
typedef struct Resource_30 Resource_30;
typedef struct Resource_4 Resource_4;
typedef struct Resource_408 Resource_408;
typedef struct Resource_a1 Resource_a1;
typedef struct Resource_a1_14 Resource_a1_14;
typedef struct Resource_a1_1C Resource_a1_1C;

/* 0x78 bytes; used by 7 functions; e.g. arg:001C9610:arg0, arg:001C9910:arg0, arg:001C9A70:arg0 */
struct CharacterModelResource_a0 {
    s16 unk_0; /* 0x0 */
    s16 primary_motion_indices[21]; /* 0x02..0x2b */
    u8 pad_2C[0x1c];
    Descriptor * unk_48; /* 0x48 */
    Resource * unk_4C; /* 0x4c */
    s32 unk_50; /* 0x50 */
    u8 pad_54[0x4];
    CharacterAuxiliaryResource * unk_58; /* 0x58 */
    Resource_a1 * unk_5C; /* 0x5c */
    s32 unk_60; /* 0x60 */
    s32 unk_64; /* 0x64 */
    Resource_a1 * unk_68; /* 0x68 */
    CharacterModelResource_a0_6C * unk_6C; /* 0x6c */
    s8 * unk_70; /* 0x70 */
    s32 unk_74; /* 0x74 */
};
typedef char dbz_size_check_CharacterModelResource_a0[1 - 2 * (sizeof(CharacterModelResource_a0) != 0x78)];

/* 0x54 bytes; used by 1 functions; e.g. arg:001C9910:arg0>0x6c, arg:001C9910:arg0>0x6c>0x40 */
struct CharacterModelResource_a0_6C {
    u8 pad_0[0x40];
    CharacterModelResource_a0_6C * unk_40; /* 0x40 */
    u8 pad_44[0xc];
    s32 unk_50; /* 0x50 */
};
typedef char dbz_size_check_CharacterModelResource_a0_6C[1 - 2 * (sizeof(CharacterModelResource_a0_6C) != 0x54)];

/* 0xc bytes; used by 6 functions; e.g. arg:0013BCF0:arg0, arg:0013E0A0:arg0, arg:00208D60:arg0 */
struct Descriptor {
    Descriptor_0 * unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
};
typedef char dbz_size_check_Descriptor[1 - 2 * (sizeof(Descriptor) != 0xc)];

/* 0x4b0 bytes; used by 34 functions; e.g. arg:0013C070:arg0, arg:001D2750:arg1, arg:001D3FF0:arg1 */
struct Resource {
    s8 * unk_0; /* 0x0 */
    Resource_4 * unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    u8 pad_10[0x20];
    Resource_30 * unk_30; /* 0x30 */
    Resource_30 * unk_34; /* 0x34 */
    s32 unk_38; /* 0x38 */
    u8 pad_3C[0x3cc];
    Resource_408 * unk_408; /* 0x408 */
    s32 unk_40C; /* 0x40c */
    s32 unk_410; /* 0x410 */
    u8 pad_414[0x4];
    s32 unk_418; /* 0x418 */
    Resource * unk_41C; /* 0x41c */
    u8 pad_420[0x4];
    s32 unk_424; /* 0x424 */
    s32 unk_428; /* 0x428 */
    Obj_001F5FD0_ret_38_42C_e * unk_42C; /* 0x42c */
    u8 pad_430[0x7c];
    s32 unk_4AC; /* 0x4ac */
};
typedef char dbz_size_check_Resource[1 - 2 * (sizeof(Resource) != 0x4b0)];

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


Resource * create_motion_object();
M2C_UNK dispatch_registered_resource_format();
Resource_a1 * get_resource_header_entry();
M2C_UNK initialize_character_auxiliary_resource_set();
Descriptor * initialize_resource_descriptor();
M2C_UNK map_character_model_secondary_motion_names();
/* The same interface as motion_object.h, without unrelated legacy prototypes. */
extern void map_motion_factory_names_to_indices(s16 *, s32, const void *, const char *const *);
M2C_UNK release_file_request();
extern const char *const D_00431454[21];

void initialize_character_model_resource(CharacterModelResource_a0 *arg0) {
    CharacterModelResource_a0_6C *temp_s1;
    Resource *temp_a2;
    Resource *temp_v1;
    Resource_a1 *temp_a0;

    if ((arg0 == NULL) || (arg0->unk_74 != 0)) {
        return;
    }
    temp_s1 = arg0->unk_6C;
    if (temp_s1 != NULL) {
        arg0->unk_6C = temp_s1->unk_40;
        arg0->unk_64 = temp_s1->unk_40->unk_50;
        dispatch_registered_resource_format(arg0->unk_64);
        temp_s1->unk_40 = NULL;
        release_file_request(temp_s1, 0);
        arg0->unk_68 = get_resource_header_entry(arg0->unk_64, 0);
        dispatch_registered_resource_format((s32) arg0->unk_68);
        arg0->unk_5C = get_resource_header_entry(arg0->unk_64, 1);
        dispatch_registered_resource_format((s32) arg0->unk_5C);
    }
    temp_a0 = arg0->unk_68;
    if (temp_a0 != NULL) {
        arg0->unk_48 = initialize_resource_descriptor(temp_a0, arg0->unk_48);
        arg0->unk_4C = create_motion_object(arg0->unk_48, 2, arg0->unk_4C);
        arg0->unk_4C->unk_4AC = arg0->unk_50;
        temp_v1 = arg0->unk_4C;
        temp_v1->unk_410 = temp_v1->unk_40C;
        temp_a2 = arg0->unk_4C;
        arg0->unk_0 = (s16) temp_a2->unk_40C;
        map_motion_factory_names_to_indices(arg0->primary_motion_indices, 21, temp_a2, D_00431454);
        if (arg0->primary_motion_indices[18] < 0) {
            arg0->primary_motion_indices[18] = arg0->primary_motion_indices[2];
        }
        map_character_model_secondary_motion_names(&arg0->pad_2C[4], arg0->unk_4C);
    }
    initialize_character_auxiliary_resource_set(arg0->unk_58, arg0->unk_4C, &arg0->unk_5C);
    arg0->unk_74 = 1;
    arg0->unk_70 = NULL;
}
