#include "m2c_prelude.h"
typedef struct { f32 a, b, c, d; } V4;
typedef struct { V4 x, y; f32 z0, z1, z2; } M2;
typedef union {
  M2 packet;
  struct {
    unsigned char ignored00[12];
    u32 kind;
    u32 actor_key;
    unsigned char ignored14[24];
  } dispatch13;
} ActionDispatch;
void FUN_00218440(s32, M2 *);
u32 advance_pseudorandom_state(s32);
void reset_character_animation_action_state(void *);
void reset_character_animation_request_state(void *);
void release_character_animation_rpc_state_if_active(u8 *);
void FUN_001abd30(void *);
void add_character_status_property_value(void *, s32, s16);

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

void FUN_001b3fe0(u8 *arg0)
{
  ActionDispatch context;
  s16 *repeat_count;
  M2C_FIELD(arg0, s16 *, 0xCAE) = (s16) (M2C_FIELD(arg0, s16 *, 0xCAC));
  M2C_FIELD(arg0, s16 *, 0xCAC) = 0x28;
  if ((M2C_FIELD(arg0, s16 *, 0xCAE)) == (M2C_FIELD(arg0, s16 *, 0xCAC)))
  {
    repeat_count = (s16 *) (((s8 *) arg0) + 0xCB0);
    *repeat_count += 1;
  }
  else
  {
    M2C_FIELD(arg0, s16 *, 0xCB0) = 0;
  }
  update_character_route_mask(arg0, -1);
  if ((M2C_FIELD(arg0, s8 *, 0x2010)) != 0)
  {
    M2C_FIELD(arg0, u16 *, 0xCB2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xCB2)) | 0x8000);
  }
  if ((M2C_FIELD(arg0, s8 *, 0x2011)) != 0)
  {
    M2C_FIELD(arg0, u16 *, 0xCB2) = (u16) ((M2C_FIELD(arg0, u16 *, 0xCB2)) | 0x4000);
  }
  context.dispatch13.actor_key = M2C_FIELD(arg0, u32 *, 0x1350);
  context.dispatch13.kind = 0;
  FUN_00218440(0xD, &context.packet);
  M2C_FIELD(arg0, s32 *, 0xB70) = 0x100;
  switch (M2C_FIELD(arg0, s16 *, 0xCB4)) {
    case 2:
      M2C_FIELD(arg0, s16 *, 0xCB4) = 0xF4;
      break;
    case 3:
      M2C_FIELD(arg0, s16 *, 0xCB4) = 0xF6;
      break;
    default: {
      s16 variant;
      if (!(M2C_FIELD(arg0, f32 *, 0x1390) - M2C_FIELD(arg0, f32 *, 0x1398) <= 0.0f)) {
        variant = 0xF8;
      } else {
        variant = 0xFA;
      }
      M2C_FIELD(arg0, s16 *, 0xCB4) = variant;
      break;
    }
  }
  M2C_FIELD(arg0, s16 *, 0xCB4) += (s16)((advance_pseudorandom_state(0x20) / 10U) & 1U);
  reset_character_animation_action_state(arg0);
  M2C_FIELD(arg0, s8 *, 0x1FF9) = 1;
  {
    u8 *dst = arg0 + 0x40;
    u8 *src = arg0 + 0x100;
    /* VU0 macro code */
    asm volatile {
      lqc2 vf1, 0(src)
      sqc2 vf1, 0(dst)
    }
  }
  M2C_FIELD(arg0, f32 *, 0xCA4) = 1.0f;
  M2C_FIELD(arg0, f32 *, 0xCA8) = 0.0f;
  M2C_FIELD(arg0, f32 *, 0xCB8) = 0.0f;
  M2C_FIELD(arg0, s8 *, 0x2003) = 0;
  M2C_FIELD(arg0, s8 *, 0x1FFD) = 0;
  M2C_FIELD(arg0, s16 *, 0x181C) = 0;
  M2C_FIELD(arg0, s8 *, 0xCBD) = 1;
  M2C_FIELD(arg0, s8 *, 0x2004) = 0;
  reset_character_animation_request_state(arg0);
  release_character_animation_rpc_state_if_active(arg0);
  FUN_001abd30(arg0 + 0x1360);
  add_character_status_property_value(arg0, 0xC, 1);
}
