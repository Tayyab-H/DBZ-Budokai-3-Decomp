#include "m2c_prelude.h"
#include "motion_object.h"
#include "character_component_state.h"
#include "character_model_resource.h"
#include "character_animation_state.h"

typedef struct {
  u8 prefix[0xC];
  s32 present;
} AnimationMotionTrack;

typedef struct {
  u8 prefix[0x10];
  s32 track_count;
  const AnimationMotionTrack *tracks;
} AnimationMotionTrackGroup;

static inline s32 animation_motion_track_exists(const MotionObject *object, u32 selector)
{
  s32 group = ((s32)selector >> 16) - 1;
  s32 track = selector & 0xFFFF;
  const AnimationMotionTrackGroup *archive;
  if (group < 0) return 0;
  if (group >= 16) return 0;
  archive = (const AnimationMotionTrackGroup *)(uintptr_t)*(const u32 *)(uintptr_t)(((u32)group << 2) + (uintptr_t)object + 0x46Cu);
  if (!archive) return 0;
  if (track >= (archive ? archive->track_count : -1)) return 0;
  if (archive->tracks[track].present == 0) return 0;
  return 1;

}
typedef struct Character3 Character3;
typedef struct Character3_0 Character3_0;
typedef struct Character3_1354 Character3_1354;
typedef struct Character3_17A0 Character3_17A0;
typedef struct Character3_B74 Character3_B74;
typedef struct CharacterAnimation CharacterAnimation;
typedef struct CharacterAnimation_538 CharacterAnimation_538;
typedef struct CharacterAnimation_53C CharacterAnimation_53C;
typedef struct Obj_001E62C0_a0_538_42C_e Obj_001E62C0_a0_538_42C_e;
typedef struct TransferCharacterModel TransferCharacterModel;
typedef struct TransferCharacterModel_a1 TransferCharacterModel_a1;

/* 0x201c bytes; used by 16 functions; e.g. arg:001B24E0:arg0, arg:001BBC60:arg0, arg:001D9290:arg0 */
struct Character3 {
    Character3_0 * unk_0; /* 0x0 */
    u8 pad_4[0x40];
    f32 unk_44; /* 0x44 */
    u8 pad_48[0xb28];
    s32 unk_B70; /* 0xb70 */
    Character3_B74 * unk_B74; /* 0xb74 */
    u8 pad_B78[0x24];
    s32 unk_B9C; /* 0xb9c */
    u8 pad_BA0[0x4];
    s32 unk_BA4; /* 0xba4 */
    s32 unk_BA8; /* 0xba8 */
    u8 pad_BAC[0x8];
    s8 * unk_BB4; /* 0xbb4 */
    u8 pad_BB8[0xa0];
    s32 unk_C58; /* 0xc58 */
    u8 pad_C5C[0x8];
    s32 unk_C64; /* 0xc64 */
    u8 pad_C68[0x34];
    s32 unk_C9C; /* 0xc9c */
    u8 pad_CA0[0x4];
    f32 unk_CA4; /* 0xca4 */
    f32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    s16 unk_CB6; /* 0xcb6 */
    f32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0x1];
    s8 unk_CBD; /* 0xcbd */
    u8 pad_CBE[0x692];
    s32 unk_1350; /* 0x1350 */
    Character3_1354 * unk_1354; /* 0x1354 */
    u8 pad_1358[0x4c];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0xe];
    s32 unk_13B4; /* 0x13b4 */
    u8 pad_13B8[0x3b8];
    s32 unk_1770; /* 0x1770 */
    u8 pad_1774[0x2c];
    Character3_17A0 * unk_17A0; /* 0x17a0 */
    u8 pad_17A4[0x8];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0xc];
    f32 unk_17BC; /* 0x17bc */
    u8 pad_17C0[0x4];
    f32 unk_17C4; /* 0x17c4 */
    u8 pad_17C8[0x54];
    s16 unk_181C; /* 0x181c */
    u8 pad_181E[0x26];
    f32 unk_1844; /* 0x1844 */
    f32 unk_1848; /* 0x1848 */
    u8 pad_184C[0x14];
    f32 unk_1860; /* 0x1860 */
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0x78];
    s32 unk_18E0; /* 0x18e0 */
    u8 pad_18E4[0x104];
    s16 unk_19E8; /* 0x19e8 */
    s16 unk_19EA; /* 0x19ea */
    s16 unk_19EC; /* 0x19ec */
    s16 unk_19EE; /* 0x19ee */
    s16 unk_19F0; /* 0x19f0 */
    u8 pad_19F2[0x66];
    s16 unk_1A58; /* 0x1a58 */
    s16 unk_1A5A; /* 0x1a5a */
    s16 unk_1A5C; /* 0x1a5c */
    u8 pad_1A5E[0x12];
    s32 unk_1A70; /* 0x1a70 */
    u8 pad_1A74[0x30];
    s32 unk_1AA4; /* 0x1aa4 */
    u8 pad_1AA8[0x248];
    s32 unk_1CF0; /* 0x1cf0 */
    u8 pad_1CF4[0x4];
    s8 * unk_1CF8; /* 0x1cf8 */
    u8 pad_1CFC[0xb8];
    u16 unk_1DB4; /* 0x1db4 */
    u8 pad_1DB6[0x202];
    f32 unk_1FB8; /* 0x1fb8 */
    u8 pad_1FBC[0x7];
    s8 unk_1FC3; /* 0x1fc3 */
    u8 pad_1FC4[0x4];
    s8 unk_1FC8; /* 0x1fc8 */
    u8 pad_1FC9[0x1d];
    s16 unk_1FE6; /* 0x1fe6 */
    s16 unk_1FE8; /* 0x1fe8 */
    u8 pad_1FEA[0x4];
    s16 unk_1FEE; /* 0x1fee */
    s16 unk_1FF0; /* 0x1ff0 */
    u8 pad_1FF2[0x2];
    s32 unk_1FF4; /* 0x1ff4 */
    u8 pad_1FF8[0x1];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x1];
    s8 unk_1FFB; /* 0x1ffb */
    u8 pad_1FFC[0x1];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x1];
    s8 unk_1FFF; /* 0x1fff */
    s8 unk_2000; /* 0x2000 */
    s8 unk_2001; /* 0x2001 */
    s8 unk_2002; /* 0x2002 */
    s8 unk_2003; /* 0x2003 */
    s8 unk_2004; /* 0x2004 */
    s8 unk_2005; /* 0x2005 */
    s8 unk_2006; /* 0x2006 */
    u8 pad_2007[0x5];
    s8 unk_200C; /* 0x200c */
    s8 unk_200D; /* 0x200d */
    u8 pad_200E[0x2];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    s8 unk_2012; /* 0x2012 */
    u8 pad_2013[0x4];
    s8 unk_2017; /* 0x2017 */
    s8 unk_2018; /* 0x2018 */
    s8 unk_2019; /* 0x2019 */
    s8 unk_201A; /* 0x201a */
    s8 unk_201B; /* 0x201b */
};
typedef char dbz_size_check_Character3[1 - 2 * (sizeof(Character3) != 0x201c)];

/* 0x674 bytes; used by 4 functions; e.g. arg:001E5C20:arg0, arg:001E62C0:arg0, arg:001E7240:arg0 */
struct CharacterAnimation {
    u8 pad_0[0x47e];
    s8 unk_47E; /* 0x47e */
    s8 unk_47F; /* 0x47f */
    s8 unk_480; /* 0x480 */
    u8 pad_481[0x7];
    f32 unk_488; /* 0x488 */
    u8 pad_48C[0x8];
    s16 unk_494; /* 0x494 */
    u8 pad_496[0x2];
    s16 unk_498; /* 0x498 */
    u8 pad_49A[0xe];
    s16 unk_4A8; /* 0x4a8 */
    s16 unk_4AA; /* 0x4aa */
    s16 unk_4AC; /* 0x4ac */
    u8 pad_4AE[0xe];
    s16 unk_4BC; /* 0x4bc */
    u8 pad_4BE[0xe];
    s16 unk_4CC; /* 0x4cc */
    u8 pad_4CE[0x2e];
    s16 unk_4FC; /* 0x4fc */
    u8 pad_4FE[0xe];
    s16 unk_50C; /* 0x50c */
    s16 unk_50E; /* 0x50e */
    s16 unk_510; /* 0x510 */
    s16 unk_512; /* 0x512 */
    u8 pad_514[0x10];
    s8 * unk_524; /* 0x524 */
    u8 pad_528[0x8];
    TransferCharacterModel_a1 * unk_530; /* 0x530 */
    u8 pad_534[0x4];
    CharacterAnimation_538 * unk_538; /* 0x538 */
    CharacterAnimation_53C * unk_53C; /* 0x53c */
    TransferCharacterModel * unk_540; /* 0x540 */
    u8 pad_544[0x4];
    s32 unk_548; /* 0x548 */
    s32 unk_54C; /* 0x54c */
    u8 pad_550[0x18];
    Character3 * unk_568; /* 0x568 */
    u8 pad_56C[0x98];
    s32 unk_604; /* 0x604 */
    f32 unk_608; /* 0x608 */
    u8 pad_60C[0x18];
    s32 unk_624; /* 0x624 */
    u8 pad_628[0x4];
    s32 unk_62C; /* 0x62c */
    f32 unk_630; /* 0x630 */
    s32 unk_634; /* 0x634 */
    s32 unk_638; /* 0x638 */
    f32 unk_63C; /* 0x63c */
    s32 unk_640; /* 0x640 */
    f32 unk_644; /* 0x644 */
    s32 unk_648; /* 0x648 */
    f32 unk_64C; /* 0x64c */
    u8 pad_650[0x4];
    f32 unk_654; /* 0x654 */
    f32 unk_658; /* 0x658 */
    u8 pad_65C[0xc];
    f32 unk_668; /* 0x668 */
    s8 unk_66C; /* 0x66c */
    u8 pad_66D[0x2];
    s8 unk_66F; /* 0x66f */
    s8 unk_670; /* 0x670 */
    s8 unk_671; /* 0x671 */
    u8 pad_672[0x2];
};
typedef char dbz_size_check_CharacterAnimation[1 - 2 * (sizeof(CharacterAnimation) != 0x674)];

/* 0x430 bytes; used by 2 functions; e.g. arg:001E62C0:arg0>0x538, arg:001E74F0:arg0>0x538 */
struct CharacterAnimation_538 {
    s8 * unk_0; /* 0x0 */
    u8 pad_4[0x410];
    s32 unk_414; /* 0x414 */
    s32 unk_418; /* 0x418 */
    s32 unk_41C; /* 0x41c */
    u8 pad_420[0x4];
    s32 unk_424; /* 0x424 */
    s32 unk_428; /* 0x428 */
    Obj_001E62C0_a0_538_42C_e * unk_42C; /* 0x42c */
};
typedef char dbz_size_check_CharacterAnimation_538[1 - 2 * (sizeof(CharacterAnimation_538) != 0x430)];

/* 0x3c bytes; used by 1 functions; e.g. arg:001E62C0:arg0>0x538>0x42c[0x1] */
struct Obj_001E62C0_a0_538_42C_e {
    u8 pad_0[0x30];
    s32 unk_30; /* 0x30 */
    s32 unk_34; /* 0x34 */
    s32 unk_38; /* 0x38 */
};
typedef char dbz_size_check_Obj_001E62C0_a0_538_42C_e[1 - 2 * (sizeof(Obj_001E62C0_a0_538_42C_e) != 0x3c)];


/* Warning: missing "jr $ra" in last block of update_character_animation_motion_state (.L001E66B8). */

struct MotionObject;
void apply_motion_object_blend(struct MotionObject *object, float parameter_blend, float apply_weight);





/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
int32_t update_character_animation_motion_state(float fparg0, void *animation_state)
{
  CharacterAnimation *arg0 = (CharacterAnimation *)animation_state;
  Obj_001E62C0_a0_538_42C_e **new_var5;
  Character3 *temp_a1;
  CharacterAnimation_538 *temp_s0;
  u32 temp_a0;
  u16 temp_a1_2;
  u32 temp_a1_3;
  s32 temp_a3;
  s32 temp_v0_2;
  s32 temp_v1;
  int new_var;
  s32 temp_v1_2;
  s32 temp_v1_3;
  s32 var_a0;
  s32 var_a1;
  Obj_001E62C0_a0_538_42C_e **new_var3;
  u16 new_var2;
  s32 var_a1_2;
  s32 var_a2_2;
  u16 var_v0;
  s32 var_v1_2;
  s16 var_v1_3;
  s32 var_v1_4;
  u8 *temp_a0_2;
  u8 *temp_a0_4;
  Obj_001E62C0_a0_538_42C_e **new_var4;
  temp_s0 = arg0->unk_538;
  temp_a1 = arg0->unk_568;
  {
    MotionObject *object = (MotionObject *)temp_s0;
    object->initialized_word_414 &= ~0xCu;
    if (arg0->unk_548 != 0 || temp_a1->unk_CAC != 0xF || temp_a1->unk_1FF9 != 1)
    {
      u32 mode = *((const u32 *)((const u8 *)arg0->unk_524 + 0x10));
      if (mode & 8u)
      {
        s16 all_bits = -1;
        object->initialized_word_414 = ((u32)(s32)object->initialized_word_414) & all_bits;
        object->initialized_word_414 |= 8u;
      }
      else if ((mode & 4u) == 0u)
      {
        s16 all_bits = -1;
        object->initialized_word_414 = ((u32)(s32)object->initialized_word_414) & all_bits;
        object->initialized_word_414 |= 4u;
      }
    }
  }
  {
    MotionObject *object = (MotionObject *)temp_s0;
    u32 selector = (u32)arg0->unk_604;
    MotionObjectParameterSet *parameters = &object->parameters_41c;
      if (parameters->encoded_channel_selector != selector)
      {
        if (0 < (s64)object->element_count)
        {
          s32 index = 0;
          u32 offset = 0;
          do
          {
            ++index;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[0] = 0xFFFFFFFFu;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[1] = 0xFFFFFFFFu;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[2] = 0xFFFFFFFFu;
            offset += 0x40;
          }
          while (index < object->element_count);
        }
        parameters->previous_frame = -1.0f;
      }
      parameters->encoded_channel_selector = selector;
    object->parameters_41c.current_frame = arg0->unk_608;
    update_motion_parameter_sets(object, 0);
  }
  temp_v1_2 = arg0->unk_62C;
  if (temp_v1_2 >= 0)
  {
    temp_a1_3 = (u32)temp_v1_2 | 0x80000u;
    if (animation_motion_track_exists((const MotionObject *)temp_s0, temp_a1_3))
    {
      MotionObject *object = (MotionObject *)temp_s0;
      MotionObjectParameterSet *parameters = &object->parameters_41c;
      if (parameters->encoded_channel_selector != temp_a1_3)
      {
        if (0 < (s64)object->element_count)
        {
          s32 index = 0;
          u32 offset = 0;
          do
          {
            ++index;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[0] = 0xFFFFFFFFu;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[1] = 0xFFFFFFFFu;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[2] = 0xFFFFFFFFu;
            offset += 0x40;
          }
          while (index < object->element_count);
        }
        parameters->previous_frame = -1.0f;
      }
      parameters->encoded_channel_selector = temp_a1_3;
      object->parameters_41c.current_frame = arg0->unk_630;
      update_motion_parameter_sets(object, 1);
    }
  }
  temp_v1_3 = arg0->unk_638;
  if (temp_v1_3 >= 0)
  {
    temp_v0_2 = (s32)((((u32)arg0->unk_634 + 1u) << 16) | (u32)temp_v1_3);
    if (animation_motion_track_exists((const MotionObject *)temp_s0, (u32)temp_v0_2)) {
      MotionObject *object = (MotionObject *)temp_s0;
      MotionObjectParameterSet *parameters = &object->parameters_41c;
      u32 selector = (u32)temp_v0_2;
      if (parameters->encoded_channel_selector != selector)
      {
        if (0 < (s64)object->element_count)
        {
          s32 index = 0;
          u32 offset = 0;
          do
          {
            ++index;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[0] = 0xFFFFFFFFu;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[1] = 0xFFFFFFFFu;
            (*(MotionTransformParameterRecord *)(uintptr_t)(parameters->records_address + offset)).auxiliary_words[2] = 0xFFFFFFFFu;
            offset += 0x40;
          }
          while (index < object->element_count);
        }
        parameters->previous_frame = -1.0f;
      }
      parameters->encoded_channel_selector = selector;
      object->parameters_41c.current_frame = arg0->unk_63C;
      update_motion_parameter_sets(object, 1);
    }
  }
  apply_motion_object_blend((struct MotionObject *)temp_s0, 0.0f, fparg0);
  if (arg0->unk_624 != (-2))
  {
    update_character_animation_track(arg0);
    if (arg0->unk_66C == 0)
    {
      transfer_character_model_motion_matrices((const CharacterMotionMatrixBinding *)arg0->unk_540, (const CharacterModelResource *)arg0->unk_530, 0);
    }
  }
  return install_character_transform_resource_context(temp_s0);
}
