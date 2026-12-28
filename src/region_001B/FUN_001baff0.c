#include "m2c_prelude.h"
extern s32 D_00468710[];
extern u8 D_003F0800[];
void reset_character_animation_action_state(void *);
void FUN_001c37f0(u8 *, f32 *);
void save_vu_matrix_and_load_optional(void *);
void rotate_loaded_vu_matrix_pair_about_y(s32);
f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);
void set_character_animation_transform(u8 *);
void update_character_meta_control_target(void *);
void FUN_001abd30(void *);
#define F(T,o) (*(T *)(arg0 + (o)))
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

void FUN_001baff0(u8 *arg0)
{
  u8 *temp_v0;
  *((s32 *) (arg0 + 0xB70)) = D_00468710[*((s16 *) (arg0 + 0x181E))];
  reset_character_animation_action_state(arg0);
  *((s16 *) (arg0 + 0xCAE)) = *((s16 *) (arg0 + 0xCAC));
  *((s16 *) (arg0 + 0xCAC)) = 0x10;
  if ((*((s16 *) (arg0 + 0xCAE))) == (*((s16 *) (arg0 + 0xCAC))))
  {
    *((s16 *) (arg0 + 0xCB0)) += 1;
  }
  else
  {
    *((s16 *) (arg0 + 0xCB0)) = 0;
  }
  update_character_route_mask(arg0, -1);
  if (*((s8 *) (arg0 + 0x2010)))
  {
    *((u16 *) (arg0 + 0xCB2)) |= 0x8000;
  }
  if (*((s8 *) (arg0 + 0x2011)))
  {
    *((u16 *) (arg0 + 0xCB2)) |= 0x4000;
  }
  if ((*((s16 *) (arg0 + 0xCB4))) == 0)
  {
    FUN_001c37f0(arg0, (f32 *)(arg0 + 0xD0));
    temp_v0 = arg0 + 0xD0;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_v0)
vsub.xyz vf1, vf0, vf1
sqc2 vf1, 0(temp_v0)
}
    if ((*((s16 *) (arg0 + 0xCAE))) == 0x10)
    {
      *((float *) (arg0 + 0x1810)) *= 1.05f;
      *((float *) (arg0 + 0x1814)) *= 0.95f;
    }
  }
  else
  {
    *((s32 *) (arg0 + 0xD0)) = 0;
    *((float *) (arg0 + 0xD4)) = 0.0f;
    *((s32 *) (arg0 + 0xD8)) = 0xBF800000;
    *((s32 *) (arg0 + 0xDC)) = 0x3F800000;
    save_vu_matrix_and_load_optional(D_003F0800);
    rotate_loaded_vu_matrix_pair_about_y(*((s32 *) (arg0 + 0x17A4)));
    {
      u8 *out = arg0 + 0xD0;
      const u8 *in = arg0 + 0xD0;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(in)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(out)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
  }
  *((float *) (arg0 + 0xD4)) = 0.0f;
  scale_normalize_xyz_copy_and_return_length(*((f32 *) (arg0 + 0x1814)), (f32 *)(arg0 + 0xD0), (const f32 *)(arg0 + 0xD0));
  *((float *) (arg0 + 0xD4)) = *((float *) (arg0 + 0x1810));
  if ((*((s16 *) (arg0 + 0x181C))) == 0)
  {
    *((s16 *) (arg0 + 0x181C)) = 1;
    *((float *) (arg0 + 0x1818)) = *((float *) (arg0 + 0x64));
  }
  if ((*((s8 *) (arg0 + 0x1FF8))) == (-1))
  {
    *((float *) (arg0 + 0x1818)) = *((float *) (arg0 + 0x1844));
  }
  *((s32 *) (arg0 + 0x1864)) = 3;
  set_character_animation_transform(arg0);
  *((s32 *) (arg0 + 0xCA4)) = 0x3F800000;
  *((s32 *) (arg0 + 0xCA8)) = 0;
  *((s32 *) (arg0 + 0xCB8)) = 0;
  *((s8 *) (arg0 + 0x2003)) = 0;
  *((s8 *) (arg0 + 0x1FFD)) = 1;
  *((s8 *) (arg0 + 0xCBD)) = 0;
  update_character_meta_control_target(arg0);
  FUN_001abd30(arg0 + 0x1360);
}



