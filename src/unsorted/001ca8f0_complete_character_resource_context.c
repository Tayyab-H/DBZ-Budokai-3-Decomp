#include "m2c_prelude.h"
typedef struct CharacterAuxiliaryResource CharacterAuxiliaryResource;
typedef struct CharacterLight2 CharacterLight2;
typedef struct CharacterModelResource_a0 CharacterModelResource_a0;
typedef struct CharacterModelResource_a0_6C CharacterModelResource_a0_6C;
typedef struct CharacterResourceContext_a0 CharacterResourceContext_a0;
typedef struct CompleteCharacterResource CompleteCharacterResource;
typedef struct Descriptor Descriptor;
typedef struct Descriptor_0 Descriptor_0;
typedef struct Obj_001F5FD0_ret_38_42C_e Obj_001F5FD0_ret_38_42C_e;
typedef struct Resource Resource;
typedef struct Resource_30 Resource_30;
typedef struct Resource_4 Resource_4;
typedef struct Resource_408 Resource_408;
typedef struct Resource_a1 Resource_a1;

/* 0x78 bytes; used by 7 functions; e.g. arg:001C9610:arg0, arg:001C9910:arg0, arg:001C9A70:arg0 */
struct CharacterModelResource_a0 {
    s16 unk_0; /* 0x0 */
    u8 pad_2[0x4];
    s16 unk_6; /* 0x6 */
    u8 pad_8[0xc];
    s16 unk_14; /* 0x14 */
    s16 unk_16; /* 0x16 */
    u8 pad_18[0xe];
    s16 unk_26; /* 0x26 */
    u8 pad_28[0x20];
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

/* 0x28 bytes; used by 6 functions; e.g. arg:001CA780:arg0, arg:001CA8F0:arg0, arg:001CAA30:arg0 */
struct CharacterResourceContext_a0 {
    CharacterModelResource_a0 * unk_0; /* 0x0 */
    CompleteCharacterResource * unk_4; /* 0x4 */
    u8 pad_8[0x4];
    s32 unk_C; /* 0xc */
    u8 pad_10[0xc];
    CharacterLight2 * unk_1C; /* 0x1c */
    s32 unk_20; /* 0x20 */
    s32 unk_24; /* 0x24 */
};
typedef char dbz_size_check_CharacterResourceContext_a0[1 - 2 * (sizeof(CharacterResourceContext_a0) != 0x28)];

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


void complete_character_resource_load(CompleteCharacterResource *);
s32 find_motion_factory_entry(const Resource_4 *, const char *);
void initialize_character_model_resource(CharacterModelResource_a0 *);
extern const char D_00469240[];
extern const char D_00469248[];

typedef struct ResourceStatusPair { s32 status; u32 word_04; } ResourceStatusPair;
void complete_character_resource_context(CharacterResourceContext_a0 *arg0)
{
  CharacterModelResource_a0 *temp_a3;
  Descriptor *temp_a2;
  Resource *temp_s2;
  s32 temp_s1;
  s32 temp_v0;
  s32 arg1;
  Descriptor *var_a0;
  if (arg0 == 0 || arg0->unk_24 != 0)
  {
    return;
  }
  {

    {
      initialize_character_model_resource(arg0->unk_0);
      complete_character_resource_load(arg0->unk_4);
      temp_a3 = arg0->unk_0;
      if (temp_a3 != ((void *) 0))
      {
        temp_a2 = temp_a3->unk_48;
        arg1 = 0;
        if (0 < temp_a2->unk_4)
        {
          var_a0 = temp_a2;
          do
          {
            var_a0->unk_8 = 0;
            arg1 += 1;
            var_a0 = (Descriptor *)((u8 *)var_a0 + 8);
          }
          while (arg1 < temp_a2->unk_4);
        }
        switch (arg0->unk_C)
        {
        case 0xE:
          temp_s2 = temp_a3->unk_4C;
          temp_s1 = find_motion_factory_entry(temp_s2->unk_4, D_00469240);
          temp_v0 = find_motion_factory_entry(temp_s2->unk_4, D_00469248);
          if (temp_s1 >= 0)
          {
            ResourceStatusPair *rows = (ResourceStatusPair *)temp_s2->unk_0 + 1;
            rows[temp_s1].status = -1;
          }
          if (temp_v0 >= 0)
          {
            ResourceStatusPair *rows = (ResourceStatusPair *)temp_s2->unk_0 + 1;
            rows[temp_v0].status = -1;
          }
          break;
        default:
          break;
        }
      }
      arg0->unk_24 = 1;
      arg0->unk_20 = 0;
    }
  }
}
