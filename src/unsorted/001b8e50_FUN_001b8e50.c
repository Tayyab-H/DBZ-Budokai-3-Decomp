#include "m2c_prelude.h"
#include "vector_math.h"
void reset_character_animation_action_state(void *);
void set_character_animation_transform(u8 *);
void update_character_meta_control_target(void *);
void FUN_001abd30(void *);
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

void FUN_001b8e50(u8 *arg0)
{
  s16 *repeat_count;
  M2C_FIELD(arg0, s16 *, 0xCAE) = (s16) (M2C_FIELD(arg0, s16 *, 0xCAC));
  M2C_FIELD(arg0, s16 *, 0xCAC) = 0x16;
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
  *((s32 *) (arg0 + 0xB70)) = (*((s8 *) (arg0 + 0x183C))) + 0x9A;
  reset_character_animation_action_state(arg0);
  *((s32 *) (arg0 + 0x1864)) = 3;
  set_character_animation_transform(arg0);
  *((f32 *) (arg0 + 0x182C)) = 1.0f + (distance_between_xyz_points((const f32 *)(arg0 + 0x650), (const f32 *)(arg0 + 0x100)) / 3.0f);
  {
    u8 *vu_ptr1 = arg0 + 0xF0;
    u8 *vu_ptr0 = arg0 + 0x650;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
  }
  *((f32 *) (arg0 + 0xCA4)) = 1.0f;
  *((f32 *) (arg0 + 0xCA8)) = 0.0f;
  *((f32 *) (arg0 + 0xCB8)) = 0.0f;
  *((s8 *) (arg0 + 0x1FFB)) = 0;
  *((s8 *) (arg0 + 0x2003)) = 0;
  *((s8 *) (arg0 + 0x1FFD)) = 1;
  *((s16 *) (arg0 + 0x181C)) = 0;
  *((s16 *) (arg0 + 0xCB4)) = 0;
  *((s8 *) (arg0 + 0xCBD)) = 0;
  update_character_meta_control_target(arg0);
  FUN_001abd30(arg0 + 0x1360);
}
