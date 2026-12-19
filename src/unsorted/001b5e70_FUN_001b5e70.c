#include "m2c_prelude.h"

extern f32 atan2f(f32 y, f32 x);
extern void FUN_001a8770(s32, s32);
extern void apply_character_animation_constraint_transform(void *, u32);
extern void reset_character_animation_action_state(void *);

static inline void
update_action_route_mask(u8 *actor, s32 route_override)
{
  if (route_override == -1) {
    route_override = M2C_FIELD(actor, s16 *, 0xCAC);
  }
  switch (route_override) {
    case 0: M2C_FIELD(actor, u16 *, 0xCB2) = 1U; break;
    case 1: M2C_FIELD(actor, u16 *, 0xCB2) = 2U; break;
    case 4: M2C_FIELD(actor, u16 *, 0xCB2) = 4U; break;
    case 5: M2C_FIELD(actor, u16 *, 0xCB2) = 8U; break;
    case 6: M2C_FIELD(actor, u16 *, 0xCB2) = 0x10U; break;
    case 7:
    case 8: M2C_FIELD(actor, u16 *, 0xCB2) = 0x20U; break;
    case 9: M2C_FIELD(actor, u16 *, 0xCB2) = 0x40U; break;
    case 11: M2C_FIELD(actor, u16 *, 0xCB2) = 0x80U; break;
    default: M2C_FIELD(actor, u16 *, 0xCB2) = 0U; break;
  }
  if (M2C_FIELD(actor, s8 *, 0x2010) != 0) {
    M2C_FIELD(actor, u16 *, 0xCB2) |= 0x8000U;
  }
  if (M2C_FIELD(actor, s8 *, 0x2011) != 0) {
    M2C_FIELD(actor, u16 *, 0xCB2) |= 0x4000U;
  }
}

void FUN_001b5e70(u8 *actor)
{
  M2C_FIELD(actor, s16 *, 0xCAE) = M2C_FIELD(actor, s16 *, 0xCAC);
  M2C_FIELD(actor, s16 *, 0xCAC) = 0x21;
  if (M2C_FIELD(actor, s16 *, 0xCAE) == M2C_FIELD(actor, s16 *, 0xCAC)) {
    M2C_FIELD(actor, s16 *, 0xCB0) += 1;
  } else {
    M2C_FIELD(actor, s16 *, 0xCB0) = 0;
  }
  /* The action becomes the route selector when there is no override. */
  update_action_route_mask(actor, -1);
  M2C_FIELD(actor, s32 *, 0x17A4) = (s32) (65536.0f *
    (atan2f(M2C_FIELD(actor, f32 *, 0x110), M2C_FIELD(actor, f32 *, 0x118)) / 6.2831855f));
  if (M2C_FIELD(actor, s16 *, 0xCB4) != 0) {
    M2C_FIELD(actor, s32 *, 0x17A4) = (M2C_FIELD(actor, s32 *, 0x17A4) + 0x8000) & 0xFFFF;
  }
  {
    u8 *position = actor + 0x40;
    u8 *saved_position = actor + 0x100;
    /* VU0 macro code */
    asm volatile {
      lqc2 vf1, 0(position)
      lqc2 vf2, 0(saved_position)
      vadd.xyz vf1, vf1, vf2
      sqc2 vf1, 0(position)
    }
  }
  {
    u8 *position = actor + 0x40;
    u8 *snapshot = actor + 0x650;
    /* VU0 macro code */
    asm {
      lqc2 vf1, 0(position)
      lqc2 vf2, 0(snapshot)
      vsub.xyz vf1, vf1, vf2
      sqc2 vf1, 0(position)
    }
  }
  /* Apply all animation constraint channels before saving the position. */
  apply_character_animation_constraint_transform(actor, 0xffffffffu);
  {
    u8 *saved_position = actor + 0x100;
    u8 *position = actor + 0x40;
    /* VU0 macro code */
    asm {
      lqc2 vf1, 0(position)
      sqc2 vf1, 0(saved_position)
    }
  }
  M2C_FIELD(actor, s32 *, 0xB70) = M2C_FIELD(actor, s16 *, 0xCB4) ? 0x86 : 0x90;
  reset_character_animation_action_state(actor);
  M2C_FIELD(actor, f32 *, 0xCA4) = 1.0f;
  M2C_FIELD(actor, f32 *, 0xCA8) = 0.0f;
  M2C_FIELD(actor, f32 *, 0xCB8) = 0.0f;
  M2C_FIELD(actor, s8 *, 0x2003) = 0;
  M2C_FIELD(actor, s8 *, 0x1FFD) = 0;
  {
    u8 *velocity = actor + 0xD0;
    /* VU0 macro code */
    asm {
      sqc2 vf0, 0(velocity)
    }
  }
  M2C_FIELD(actor, s8 *, 0x1FFC) = 1;
  FUN_001a8770(2, 0);
}
