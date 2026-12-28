#include "m2c_prelude.h"

void FUN_001e9b00(s32 mode, s32 command, u32 selection_mask, void *output_record, f32 offset, f32 scale);
s32 FUN_0021c660(s32 handle);
void FUN_00226030(s32 event_code, const void *event_record);
u32 advance_pseudorandom_state(s32 count);
u32 apply_character_animation_distance_delta(f32 amount, void *actor, u32 flags);
s32 apply_character_animation_value_delta(f32 amount, void *actor, u32 flags);
s32 apply_character_health_delta(void *actor, s32 requested_delta, u32 flags);
void evaluate_character_animation_condition(u8 *actor, u32 condition);
extern u8 *D_00470570;
extern u8 D_004E0660[];

typedef struct ActorAnimationHandle {
  u8 unknown_0000[0x1350];
  s32 handle;
  u8 unknown_1354[0x470];
  f32 amount_factor;
  u8 unknown_17c8[0x7F0];
  f32 adjustment;
  u8 unknown_1fbc[0x32];
  s16 pending_skill;
  s16 active_skill;
  u8 unknown_1ff2[2];
  f32 scene_snapshot;
} ActorAnimationHandle;

typedef struct SkillAnimationContext {
  u8 unknown_0000[0xD0];
  s32 health_delta;
  s32 distance_delta;
  s32 upper_adjustment;
  s32 lower_adjustment;
  f32 timing_start;
  f32 timing_end;
} SkillAnimationContext;

void FUN_001ddd50(void *actor)
{
  ActorAnimationHandle *arg0 = actor;


  char new_var8;
  f32 temp_f0;
  f32 temp_f0_2;
  f32 temp_f1;
  f32 var_f2;
  f32 var_f4;
  f32 var_f3;



  int new_var4;

  s32 value_delta;
  s16 temp_a1;
  float new_var2;
  s16 temp_v1;
  int new_var9;
  s16 temp_v1_3;
  s16 temp_v1_4;
  u8 temp_v1_2;
  s8 *new_var3;
  temp_v1 = arg0->pending_skill;
  if (temp_v1 != 0)
  {
  s32 sp64;
  const u8 *var_s2;
  SkillAnimationContext *new_var6;
    arg0->active_skill = temp_v1;
    arg0->pending_skill = 0;
    arg0->scene_snapshot = M2C_FIELD(D_00470570, const f32 *, 0x8908);
    evaluate_character_animation_condition((u8 *) arg0, 2);
    temp_a1 = arg0->active_skill;
    var_s2 = D_004E0660 + temp_a1 * 0x28;
    if (var_s2[0x15] == 0x71)
    {
      arg0->active_skill = (s16) (((advance_pseudorandom_state(0x20) / 10u) & 0xFu) + 0x242u);
      var_s2 = D_004E0660 + (arg0->active_skill * 0x28);
    }


    new_var6 = (SkillAnimationContext *) (u32) FUN_0021c660(arg0->handle);
    switch (var_s2[0x15])
    {



      case 0x64:
        temp_v1_3 = M2C_FIELD(var_s2, s16 *, 0x16);
        if (temp_v1_3 >= 0)
      {
        new_var4 = temp_v1_3 * 100;
        var_f2 = (f32) new_var4;
        sp64 = (s32) (0.5f + var_f2 * (100.0f + arg0->adjustment) / 100.0f);
      }
      else
      {
        var_f2 = ((const ActorAnimationHandle *) arg0)->adjustment;
        var_f2 = (((f32) (-temp_v1_3)) * (100.0f + var_f2)) / 100.0f;
        var_f2 = (var_f2 > 0.0f) ? var_f2 : 0.0f;

        temp_f1 = var_f2 * ((const ActorAnimationHandle *) arg0)->amount_factor;
        sp64 = (s32) (0.5f + temp_f1) / 100;
        
      }
        sp64 = (sp64 > 1) ? sp64 : 1;
        apply_character_health_delta(arg0, -sp64, 0);
        new_var6->health_delta = sp64;
        arg0->active_skill = 0;
        

        break;

      case 0x65:
        
        ;
        ;
        {
          const s16 raw_amount = M2C_FIELD(var_s2, const s16 *, 0x16);
          const f32 adjustment = arg0->adjustment;
          new_var4 = raw_amount * 100;
          new_var2 = (f32) new_var4;
          temp_f1 = new_var2 * (100.0f + adjustment);
          new_var2 = temp_f1 / 100.0f;
          sp64 = (s32) (0.5f + new_var2);
        }
        sp64 = (sp64 > 1) ? sp64 : 1;
        apply_character_animation_distance_delta((f32) -sp64, arg0, 0x10);
        new_var6->distance_delta = sp64;
        arg0->active_skill = 0;
        break;

      case 0x66: {
  const s16 *skill_amounts;
  s32 distance;
  int new_var5;
        f32 rounding_bias;
        skill_amounts = (const s16 *) (var_s2 + 0x16);
        temp_v1_4 = skill_amounts[0];
        
        if (temp_v1_4 >= 0)
      {
        var_f3 = 100.0f + arg0->adjustment;
        rounding_bias = 0.5f;
        {
          const s32 scaled_amount = temp_v1_4 * 100;
          sp64 = (s32) (rounding_bias + (f32) scaled_amount * var_f3 / 100.0f);
        }
        
      }
      else
      {
        {
          const f32 pending_amount = (f32) (-temp_v1_4);
          const f32 adjustment = arg0->adjustment;
          f32 scaled_amount;
          var_f3 = 100.0f + adjustment;
          scaled_amount = pending_amount * var_f3;
          var_f4 = scaled_amount / 100.0f;
        }
        var_f4 = (var_f4 > 0.0f) ? var_f4 : 0.0f;
        rounding_bias = 0.5f;
        sp64 = (s32) (rounding_bias + var_f4 * arg0->amount_factor) / 100;
      }
        
        sp64 = (sp64 > 1) ? sp64 : 1;
        new_var5 = skill_amounts[1] * 100;
        distance = (s32) (rounding_bias + (f32) new_var5 * var_f3 / 100.0f);
        distance = (distance > 1) ? distance : 1;
        apply_character_health_delta(arg0, -sp64, 0);
        apply_character_animation_distance_delta((f32) -distance, arg0, 0x10);
        new_var6->health_delta = sp64;
        new_var6->distance_delta = distance;
        arg0->active_skill = 0;
        break;

      }

      case 0x67:
        
        var_f2 = (f32) (M2C_FIELD(var_s2, s16 *, 0x16) * 100);
        value_delta = (s32) (var_f2 * (100.0f + arg0->adjustment) / 100.0f);
        value_delta = (value_delta > 1) ? value_delta : 1;
        
        apply_character_animation_value_delta((f32) -value_delta, arg0, 0);
        arg0->active_skill = 0;
        break;

      case 0x68:
        M2C_FIELD(new_var6, s32 *, 0xD4) = (s32) ((f32) M2C_FIELD(var_s2, s16 *, 0x16) * (100.0f + M2C_FIELD(arg0, f32 *, 0x1FB8)) / 100.0f);
        new_var6->timing_end = (f32) M2C_FIELD(var_s2, s16 *, 0x18);
        new_var6->timing_start = (f32) M2C_FIELD(var_s2, s16 *, 0x18);
        break;

      case 0x69:

      case 0x6A:
        
        M2C_FIELD(new_var6, s32 *, 0xD8) = (s32) ((f32) M2C_FIELD(var_s2, s16 *, 0x16) * (100.0f + M2C_FIELD(arg0, f32 *, 0x1FB8)) / 100.0f);
        M2C_FIELD(new_var6, f32 *, 0xE4) = 60.0f * (f32) M2C_FIELD(var_s2, s16 *, 0x18);
        M2C_FIELD(new_var6, f32 *, 0xE0) = 60.0f * (f32) M2C_FIELD(var_s2, s16 *, 0x18);

        break;
      case 0x6B:
        temp_f0_2 = (f32) -M2C_FIELD(var_s2, s16 *, 0x18) * (100.0f - M2C_FIELD(arg0, f32 *, 0x1FB8)) / 100.0f;
        M2C_FIELD(new_var6, s32 *, 0xD8) = (s32) ((f32) M2C_FIELD(var_s2, s16 *, 0x16) * (100.0f + M2C_FIELD(arg0, f32 *, 0x1FB8)) / 100.0f);
        M2C_FIELD(new_var6, s32 *, 0xDC) = (s32) temp_f0_2;
        break;

      case 0x6C:
        M2C_FIELD(new_var6, s32 *, 0xDC) = (s32) ((f32) M2C_FIELD(var_s2, s16 *, 0x16) * (100.0f + M2C_FIELD(arg0, f32 *, 0x1FB8)) / 100.0f);
        M2C_FIELD(new_var6, f32 *, 0xE4) = 60.0f * (f32) M2C_FIELD(var_s2, s16 *, 0x18);
        M2C_FIELD(new_var6, f32 *, 0xE0) = 60.0f * (f32) M2C_FIELD(var_s2, s16 *, 0x18);
        break;

      case 0x6D:

      case 0x6E:

      case 0x70:
        M2C_FIELD(new_var6, f32 *, 0xE4) = 60.0f * (f32) M2C_FIELD(var_s2, s16 *, 0x16);
        
        M2C_FIELD(new_var6, f32 *, 0xE0) = 60.0f * (f32) M2C_FIELD(var_s2, s16 *, 0x16);
        break;

      case 0x6F:
        break;
      default:
        return;

    }
    {
      struct {
        u32 context_token;
        s32 effect;
        s32 unused_payload;
      } notice;


      notice.context_token = M2C_FIELD(arg0, const u32 *, 0x1350);
      notice.effect = (s32) var_s2[0x15];
      FUN_00226030(0x32, &notice);
      FUN_001e9b00(1, 0x27, 0, 0, 0.0f, 1.0f);
    }


  }


}














