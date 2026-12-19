#include "m2c_prelude.h"

#include "vector_math.h"
void FUN_001abd30(void *);
void FUN_001c37f0(u8 *, float *);
void release_character_animation_rpc_state_if_active(u8 *);
void reset_character_animation_action_state(void *);
void reset_character_animation_request_state(void *);
void set_character_animation_transform(void *);
void update_character_meta_control_target(void *);

static inline void update_character_route_mask(u8 *actor, s32 route_override)
{
  if (route_override == -1) {
    route_override = M2C_FIELD(actor, s16 *, 0xCAC);
  }
  switch (route_override)
  {
    case 0:
      M2C_FIELD(actor, u16 *, 0xCB2) = 1U;
      break;

    case 1:
      M2C_FIELD(actor, u16 *, 0xCB2) = 2U;
      break;

    case 4:
      M2C_FIELD(actor, u16 *, 0xCB2) = 4U;
      break;

    case 5:
      M2C_FIELD(actor, u16 *, 0xCB2) = 8U;
      break;

    case 6:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x10U;
      break;

    case 7:
    case 8:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x20U;
      break;

    case 9:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x40U;
      break;

    case 11:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x80U;
      break;

    default:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0U;
      break;

  }

}

void FUN_001b80d0(u8 *actor)
{
  s16 *repeat_count;
  u8 *negate_vector;
  M2C_FIELD(actor, s16 *, 0xCAE) = (s16) (M2C_FIELD(actor, s16 *, 0xCAC));
  M2C_FIELD(actor, s16 *, 0xCAC) = 0x19;
  if ((M2C_FIELD(actor, s16 *, 0xCAE)) == (M2C_FIELD(actor, s16 *, 0xCAC)))
  {
    repeat_count = (s16 *) (((s8 *) actor) + 0xCB0);
    *repeat_count += 1;
  }
  else
  {
    M2C_FIELD(actor, s16 *, 0xCB0) = 0;
  }
  update_character_route_mask(actor, -1);
  if ((M2C_FIELD(actor, s8 *, 0x2010)) != 0)
  {
    M2C_FIELD(actor, u16 *, 0xCB2) = (u16) ((M2C_FIELD(actor, u16 *, 0xCB2)) | 0x8000);
  }
  if ((M2C_FIELD(actor, s8 *, 0x2011)) != 0)
  {
    M2C_FIELD(actor, u16 *, 0xCB2) = (u16) ((M2C_FIELD(actor, u16 *, 0xCB2)) | 0x4000);
  }
  M2C_FIELD(actor, s32 *, 0x1864) = 1;
  set_character_animation_transform(actor);
  M2C_FIELD(actor, s32 *, 0xB70) = (s32) ((M2C_FIELD(actor, s16 *, 0x17FA)) + 0x40);
  if ((M2C_FIELD(actor, s8 *, 0x1FF9)) != 0)
  {
    M2C_FIELD(actor, s32 *, 0xB70) = (s32) ((M2C_FIELD(actor, s32 *, 0xB70)) + 0x100);
  }
  reset_character_animation_action_state(actor);
  M2C_FIELD(actor, f32 *, 0xCA4) = 1.0f;
  M2C_FIELD(actor, f32 *, 0xCA8) = 0.0f;
  M2C_FIELD(actor, s32 *, 0xCB8) = 0;
  M2C_FIELD(actor, s8 *, 0x2003) = 0;
  M2C_FIELD(actor, s8 *, 0x1FFD) = 1;
  M2C_FIELD(actor, s16 *, 0x181C) = 0;
  M2C_FIELD(actor, s8 *, 0xCBD) = 0;
  FUN_001c37f0(actor, (float *)(actor + 0xD0));
  negate_vector = actor + 0xD0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(negate_vector)
vsub.xyz vf1, vf0, vf1
sqc2 vf1, 0(negate_vector)
}
  scale_normalize_xyz_copy_and_return_length(M2C_FIELD(actor, float *, 0x1800), (float *)(actor + 0xD0), (const float *)(actor + 0xD0));
  reset_character_animation_request_state(actor);
  release_character_animation_rpc_state_if_active(actor);
  if ((M2C_FIELD(actor, s8 *, 0x2008)) == 0)
  {
    update_character_meta_control_target(actor);
  }
  FUN_001abd30(actor + 0x1360);
  M2C_FIELD(actor, s32 *, 0x1770) = 0;
  M2C_FIELD(actor, s32 *, 0x1774) = 0;
}
