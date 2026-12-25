#include "m2c_prelude.h"
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void initialize_identity_matrix(void *);
extern void apply_character_animation_constraint_transform(void *, u32);
extern void update_character_animation_heading(f32, void *, s32);
extern u8 D_003F0800[];
extern u8 *D_00470570;

s32 FUN_001cf100(void *arg0, u8 *arg1)
{
  u128 sp50;
  u128 sp40;
  u8 *obj;
  u8 *position;
  f32 degrees;
  u32 flags = *((u32 *)((*((u8 **)(arg1 + 0x2C))) + 4));
  u32 index = *((u32 *)((*((u8 **)(arg1 + 0x2C))) + 8));
  s32 mode = flags & 0xF0000;
  f32 angle_units;
  s32 angle;
  degrees = *((f32 *)(*((u8 **)(arg1 + 0x2C))));
  angle_units = 65536.0f * (degrees / 360.0f);
  obj = ((u8 **)(D_00470570 + 0x8934))[index];
  angle = (s32)angle_units;
  switch (mode)
  {
    case 0:

    case 0x10000:
      *((s32 *) (obj + 0x17A4)) = angle;
      break;

    case 0x20000:


    {
      u8 *table = *((u8 **) (obj + 0xB88));
      s32 n = *((s32 *) (table + 0x40C));
      u8 *entry;
      u8 *transformed;
      if (n < 0)
      {
        entry = 0;
      }
      else
      {

        entry = ((u8 **)(table + 8))[n];
      }
      position = (u8 *)((u32)entry + 0x50);
      save_vu_matrix_and_load_optional(D_003F0800);
      rotate_loaded_vu_matrix_pair_about_y(*((s32 *) (obj + 0x17A4)));
      {
        u8 *vu_ptr1 = (u8 *) (&sp40);
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(vu_ptr1)
}
      }
      initialize_identity_matrix(0);
      rotate_loaded_vu_matrix_pair_about_y(angle);
      transformed = (u8 *)&sp50;
      {
        u8 *vu_ptr0 = (u8 *) (&sp40);
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(transformed)
}
      }
      {
        u8 *difference = (u8 *)&sp50;
        u8 *vu_ptr0 = (u8 *) (&sp40);
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(difference)
lqc2 vf2, 0(vu_ptr0)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(difference)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
      }
      {
        u8 *vu_ptr1 = obj + 0x40;
        u8 *vu_ptr0 = (u8 *) (&sp50);
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr1)
lqc2 vf2, 0(vu_ptr0)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
      }
      *((s32 *) (obj + 0x17A4)) = ((*((s32 *) (obj + 0x17A4))) + angle) & 0xFFFF;
    }
      break;

    case 0x30000:
      *((s32 *) (obj + 0x17A4)) = ((*((s32 *) ((*((u8 **) (obj + 0x1354))) + 0x17A4))) + angle) & 0xFFFF;
      break;

  }

  apply_character_animation_constraint_transform(obj, -1);
  update_character_animation_heading(0.0f, obj, 0);
  return 1;
}




