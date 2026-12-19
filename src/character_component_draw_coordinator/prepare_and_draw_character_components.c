#include "m2c_prelude.h"
typedef struct CharacterAuxiliaryResource CharacterAuxiliaryResource;
typedef struct CharacterLight2 CharacterLight2;
typedef struct CharacterModelResource_a0 CharacterModelResource_a0;
typedef struct CharacterModelResource_a0_6C CharacterModelResource_a0_6C;
typedef struct CharacterResourceContext_a0 CharacterResourceContext_a0;
typedef struct CompleteCharacterResource CompleteCharacterResource;
typedef struct Descriptor Descriptor;
typedef struct Obj_001F5FD0_ret_38_42C_e Obj_001F5FD0_ret_38_42C_e;
typedef struct Resource Resource;
typedef struct Resource_30 Resource_30;
typedef struct Resource_4 Resource_4;
typedef struct Resource_408 Resource_408;
typedef struct Resource_a1 Resource_a1;

/* 0xc bytes; used by 2 functions; e.g. arg:00237840:arg0, g:00470570>0x0>0x268, arg:001CA780:arg0>0x1c */
struct CharacterLight2 {
    u8 pad_0[0x4];
    s32 unk_4; /* 0x4 */
    u16 unk_8; /* 0x8 */
    u8 pad_A[0x2];
};
typedef char dbz_size_check_CharacterLight2[1 - 2 * (sizeof(CharacterLight2) != 0xc)];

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


M2C_UNK build_transform_scene_matrix_vectors();
M2C_UNK dispatch_character_light_update();
M2C_UNK draw_character_component_set_with_cloth_components();
M2C_UNK pop_vu_register_states();
M2C_UNK prepare_character_component_render_state();
M2C_UNK push_vu_register_state();
M2C_UNK select_character_transform_matrix();
M2C_UNK set_render_context_mode();
M2C_UNK update_render_context_slot();
M2C_UNK write_render_scaled_basis();

void prepare_and_draw_character_components(CharacterResourceContext_a0 *arg0, s32 arg1)
{
  f32 spA0[16];
  f32 sp60[16];
  f32 stack[6];
  s32 i;
  CharacterLight2 *temp_a0;
  Resource *temp_s2;
  u8 *temp_v0;
  if ((arg0 != ((void *) 0)) && (arg0->unk_0 != ((void *) 0)))
  {
    temp_a0 = arg0->unk_1C;
    if (temp_a0 != ((void *) 0))
    {
      dispatch_character_light_update(temp_a0);
      temp_s2 = arg0->unk_0->unk_4C;
      stack[5] = (stack[4] = 2.0f) * 2.0f;
      push_vu_register_state(0);
      select_character_transform_matrix(temp_s2, arg0->unk_0->unk_0);
      {
        u8 *vu_ptr0 = (u8 *) stack;
        /* VU0 macro code */
asm {
sqc2 vf31, 0(vu_ptr0)
}
      }
      pop_vu_register_states(1);
      build_transform_scene_matrix_vectors(sp60, stack, arg0->unk_1C->unk_8);
      set_render_context_mode(1);
      write_render_scaled_basis(sp60, spA0, &spA0[12]);
      i = 0;
      goto test;
      loop:
      temp_v0 = ((u8 *) sp60) + ((u32)i << 4);
      update_render_context_slot(i, 1, temp_v0, ((u8 *) spA0) + ((u32)i << 4));
      i++;
      test:
      if (i < 4) goto loop;

    }
    prepare_character_component_render_state(arg0->unk_0, arg1);
    draw_character_component_set_with_cloth_components(arg0->unk_0->unk_58);
  }
}




