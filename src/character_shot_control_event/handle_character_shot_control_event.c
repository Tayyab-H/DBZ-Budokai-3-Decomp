#include "m2c_prelude.h"

typedef union ShotVector {
    u128 aligned;
    f32 axis[4];
} ShotVector;
typedef struct ShotEventSlot {
    ShotVector position;
    ShotVector direction;
    ShotVector character_position;
    ShotVector normalized_direction;
    void *task;
    f32 candidate_distance;
    s16 active;
    s16 selector;
    s8 candidate_index;
    s8 mode;
    s8 character_code;
    s8 render_character_id;
} ShotEventSlot;
typedef union ShotDispatch {
    u128 aligned[2];
    struct {
        void *record;
        const ShotVector *direction;
        void *render_character;
    } args;
} ShotDispatch;

extern u8 *D_00470570;
extern const u8 D_003F0800[];
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern s32 FUN_001db320(void *);
extern void FUN_0021afe0(s32, ShotDispatch *);
extern void FUN_00246d50(void *);
extern void FUN_001e9b00(s32, s32, s32, s32, f32, f32);
extern void push_vu_register_state(const void *);
extern void pop_vu_register_states(s32);
extern void rotate_vu_matrix_xz_basis(f32);
extern void apply_character_shot_animation_adjustment(void *, s32);
extern void start_character_shot_control_task(void *, s32, s32, s32, const void *, const void *);

typedef struct ShotFrame {
    ShotVector rotated;
    ShotVector normalized;
    ShotDispatch dispatch;
} ShotFrame;

s32 handle_character_shot_control_event(ShotEventSlot *input_slot, u32 input_kind)
{
  ShotFrame f;
  u32 kind = input_kind;
  s32 result = 1;
  ShotEventSlot *slot = input_slot;
  u8 *opponent;
  s32 id;
  u8 *new_var;
  new_var = (D_00470570 + ((((u32) result) - ((u32) input_slot->character_code)) * 0x2020u)) + 0x830;
  id = input_slot->render_character_id;
  opponent = new_var;
  normalize_xyz_copy_and_return_length(&f.normalized, &slot->direction);
  switch (kind)
  {
    case 0:
      result = FUN_001db320(opponent);
      slot->active = 0;
      slot->task = 0;
      switch (result)
    {
      case 2:
        f.dispatch.args.record = opponent + 0x130;
        f.dispatch.args.direction = &f.normalized;
        f.dispatch.args.render_character = (D_00470570 + (((u32) id) * 0x2020u)) + 0x830;
        FUN_0021afe0(2, &f.dispatch);
        break;

      case 3:

      case 4:
      {
        ShotVector *out;
        const ShotVector *in;
        FUN_001e9b00(1, 0x19, 0, 0, 0.0f, 1.0f);
        push_vu_register_state(D_003F0800);
        rotate_vu_matrix_xz_basis(0.78539818525314331055f);
        out = &f.rotated;
        in = &slot->direction;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(in)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(out)
}
        if (f.rotated.axis[1] < 0.0f)
        {
          f.rotated.axis[1] = -f.rotated.axis[1];
        }
        f.rotated.axis[1] += 1.9f;
        pop_vu_register_states(1);
        start_character_shot_control_task(opponent, 1, 2, -(slot->render_character_id + 1), &slot->position, &f.rotated);
        f.dispatch.args.record = opponent + 0x130;
        f.dispatch.args.direction = &f.normalized;
        f.dispatch.args.render_character = (D_00470570 + (((u32) id) * 0x2020u)) + 0x830;
        FUN_0021afe0(3, &f.dispatch);
        if (result == 3)
        {
          apply_character_shot_animation_adjustment(opponent, 3);
        }
        break;
      }

      case 5:

      case 6:
        FUN_001e9b00(1, 0x1A, 0, 0, 0.0f, 1.0f);
        start_character_shot_control_task(opponent, 1, 3, -(slot->render_character_id + 1), &slot->position, 0);
        f.dispatch.args.record = opponent + 0x130;
        f.dispatch.args.direction = &f.normalized;
        f.dispatch.args.render_character = (D_00470570 + (((u32) id) * 0x2020u)) + 0x830;
        FUN_0021afe0(4, &f.dispatch);
        apply_character_shot_animation_adjustment(opponent, 5);
        break;

    }

      break;

    case 1:
      if (slot->character_code == 0)
    {
      FUN_001e9b00(result, 0x1D, 0, 0, 0.0f, 1.0f);
    }
      f.dispatch.args.direction = &f.normalized;
      f.dispatch.args.record = slot;
      f.dispatch.args.render_character = (D_00470570 + (((u32) id) * 0x2020u)) + 0x830;
      FUN_0021afe0(2, &f.dispatch);
      slot->active = 0;
      slot->task = 0;
      break;

    case 2:
      result = 0;
      break;

    case 3:
      FUN_001e9b00(result, 0x1D, 0, 0, 0.0f, 1.0f);
      f.dispatch.args.direction = &f.normalized;
      f.dispatch.args.record = slot;
      f.dispatch.args.render_character = (D_00470570 + (((u32) id) * 0x2020u)) + 0x830;
      FUN_0021afe0(2, &f.dispatch);
      slot->active = 0;
      slot->task = 0;
      break;

    case 4:
      FUN_001e9b00(result, 0x1E, 0, 0, 0.0f, 1.0f);
      f.dispatch.args.direction = &f.normalized;
      f.dispatch.args.record = slot;
      f.dispatch.args.render_character = (D_00470570 + (((u32) id) * 0x2020u)) + 0x830;
      FUN_0021afe0(6, &f.dispatch);
      slot->active = 0;
      slot->task = 0;
      break;

    case 6:
      FUN_00246d50(opponent);
      slot->active = 0;
      slot->task = 0;
      break;

  }

  return result;
}

