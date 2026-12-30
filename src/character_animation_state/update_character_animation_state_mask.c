#include "m2c_prelude.h"

M2C_UNK dispatch_character_light_scene_callback();
s32 read_character_light_mode_entry(void *);
extern s32 D_00470570;

void update_character_animation_state_mask(u8 *arg0, u32 arg1)
{
  M2C_UNK saved_reg_s0;
  s32 sp40[12];
  s32 var_s0;
  u32 var_a1;
  var_s0 = saved_reg_s0;
  var_a1 = arg1;
  if (var_a1 == (-1U))
  {
    var_a1 = read_character_light_mode_entry(*((void **) (((s8 *) arg0) + 0x52C)));
  }
  switch (var_a1)
  {
    case 1:

    case 5:
      var_s0 = ((*((s32 *) (((s8 *) arg0) + 0x548))) == 0) ? (1) : (3);
      var_s0 = var_s0 + (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x568)))) + 0x1350)));
      break;

    case 0:
      var_s0 = 0;
      break;

    case 2:

    case 3:

    case 4:
      var_s0 = ((*((s32 *) (((s8 *) arg0) + 0x548))) == 0) ? (1) : (3);
      var_s0 = var_s0 + (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x568)))) + 0x1350)));
      sp40[0] = var_a1;
      sp40[4] = D_00470570 + 0x264;
      dispatch_character_light_scene_callback(0, var_s0, &sp40[0], 3);
      break;

  }

  *((s32 *) (((s8 *) arg0) + 0x5F0)) = (s32) (0x100 << var_s0);
}

