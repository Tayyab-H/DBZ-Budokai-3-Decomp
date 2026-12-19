#include "m2c_prelude.h"
typedef struct CharacterAnimationEvent CharacterAnimationEvent;
typedef struct CharacterAnimationEvent_1A0 CharacterAnimationEvent_1A0;
typedef struct CharacterAnimationEvent_a1 CharacterAnimationEvent_a1;

/* 0x248 bytes; used by 11 functions; e.g. arg:001D0730:arg0, arg:001D0860:arg0, arg:001D0A20:arg0 */
struct CharacterAnimationEvent {
    u8 pad_0[0x180];
    CharacterAnimationEvent * unk_180; /* 0x180 */
    s8 * unk_184; /* 0x184 */
    s8 * unk_188; /* 0x188 */
    s8 * unk_18C; /* 0x18c */
    s8 * unk_190; /* 0x190 */
    s8 * unk_194; /* 0x194 */
    s8 * unk_198; /* 0x198 */
    s8 * unk_19C; /* 0x19c */
    CharacterAnimationEvent_1A0 * unk_1A0; /* 0x1a0 */
    u8 pad_1A4[0x4];
    s8 unk_1A8; /* 0x1a8 */
    s8 unk_1A9; /* 0x1a9 */
    s8 unk_1AA; /* 0x1aa */
    s8 unk_1AB; /* 0x1ab */
    s8 unk_1AC; /* 0x1ac */
    s8 unk_1AD; /* 0x1ad */
    s8 unk_1AE; /* 0x1ae */
    s8 unk_1AF; /* 0x1af */
    s8 unk_1B0; /* 0x1b0 */
    u8 pad_1B1[0x3];
    s32 unk_1B4; /* 0x1b4 */
    s32 unk_1B8; /* 0x1b8 */
    f32 unk_1BC; /* 0x1bc */
    CharacterAnimationEvent_a1 * unk_1C0; /* 0x1c0 */
    s16 unk_1C4; /* 0x1c4 */
    s16 unk_1C6; /* 0x1c6 */
    s16 unk_1C8; /* 0x1c8 */
    u8 pad_1CA[0xe];
    s16 unk_1D8; /* 0x1d8 */
    s16 unk_1DA; /* 0x1da */
    s16 unk_1DC; /* 0x1dc */
    u8 pad_1DE[0xe];
    s16 unk_1EC; /* 0x1ec */
    u8 pad_1EE[0xe];
    s16 unk_1FC; /* 0x1fc */
    u8 pad_1FE[0xe];
    s32 unk_20C; /* 0x20c */
    u8 pad_210[0x1c];
    s16 unk_22C; /* 0x22c */
    u8 pad_22E[0xe];
    s16 unk_23C; /* 0x23c */
    s16 unk_23E; /* 0x23e */
    s16 unk_240; /* 0x240 */
    s16 unk_242; /* 0x242 */
    f32 unk_244; /* 0x244 */
};
typedef char dbz_size_check_CharacterAnimationEvent[1 - 2 * (sizeof(CharacterAnimationEvent) != 0x248)];

/* 0x30 bytes; used by 1 functions; e.g. arg:001D0A20:arg1, arg:001D0A20:arg0>0x1c0 */
struct CharacterAnimationEvent_a1 {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s8 * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_CharacterAnimationEvent_a1[1 - 2 * (sizeof(CharacterAnimationEvent_a1) != 0x30)];


M2C_UNK select_initial_animation_event_id();
extern void (*D_004692E0[])(void *, f32, f32);
extern CharacterAnimationEvent *D_00470588;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54], gap at: 0x8. */
void update_character_animation_event_records(CharacterAnimationEvent *arg0, CharacterAnimationEvent_a1 *arg1, s32 arg2, s32 arg3, f32 fparg0)
{
  s32 var_s1;
  int var_s0;
  int new_var;
  s8 *temp_a0;
  u8 *temp_a2;
  u8 *temp_a3;
  arg0->unk_1C6 = 0;
  arg0->unk_1C8 = 0;
  arg0->unk_1D8 = 0;
  arg0->unk_1DC = 0;
  arg0->unk_1EC = 0;
  arg0->unk_1FC = 0;
  arg0->unk_20C = 0;
  arg0->unk_22C = 0;
  arg0->unk_23C = 0;
  arg0->unk_240 = 0;
  if (arg0->unk_1C0 != arg1)
  {
    arg0->unk_1C4 = 0;
    arg0->unk_1BC = -1.0f;
    arg0->unk_1B4 = 0x3F800000;
    arg0->unk_1B8 = 0;
    temp_a3 = &arg0->pad_0[0xC0];
    arg0->unk_1AE = 0;
    temp_a2 = &arg0->pad_0[0xF0];
    arg0->unk_1AF = 0;
    arg0->unk_1B0 = 0;
    arg0->unk_1A8 = 0;
    arg0->unk_1A0 = (void *) 0;
    arg0->unk_180 = arg0;
    arg0->unk_184 = (s8 *) (&arg0->pad_0[0x30]);
    arg0->unk_188 = (s8 *) (&arg0->pad_0[0x60]);
    arg0->unk_18C = (s8 *) (&arg0->pad_0[0x90]);
    arg0->unk_190 = (s8 *) temp_a3;
    arg0->unk_194 = (s8 *) temp_a2;
    arg0->unk_198 = (s8 *) (&arg0->pad_0[0x120]);
    arg0->unk_19C = (s8 *) (&arg0->pad_0[0x150]);
    arg0->unk_1A9 = 0;
    ;
    arg0->unk_1AA = 0;
    arg0->unk_1AB = 0;
    arg0->unk_1AC = 0;
    arg0->unk_1AD = 0;
    arg0->unk_244 = 0.0f;
    select_initial_animation_event_id(arg0, arg1, temp_a2, temp_a3);
  }
  if (arg0->unk_1BC != fparg0)
  {
    D_00470588 = arg0;
    var_s1 = 0;
    if (var_s1 < arg1->unk_28)
    {
    var_s0 = 0;
    do
    {
      temp_a0 = &arg1->unk_2C[var_s0];
      D_004692E0[*(u16 *)temp_a0](temp_a0, arg0->unk_1BC, fparg0);
      var_s1 += 1;
      var_s0 += 8;
    } while (var_s1 < arg1->unk_28);
    }
    arg0->unk_1BC = fparg0;
    arg0->unk_1C0 = arg1;
  }
}


