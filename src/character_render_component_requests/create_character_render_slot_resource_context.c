#include "m2c_prelude.h"

u8 * create_character_resource_context();
extern s32 D_00428AB0[];
extern s16 D_00447450[][12][4];

s32 create_character_render_slot_resource_context(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
  s32 new_var;
  u8 *temp_t1;
  u8 *temp_v0;
  u8 *temp_v0_2;
  temp_v0 = (u8 *) ((arg1 << 2) + (u32) arg0);
  if ((*((u8 **) (((s8 *) temp_v0) + 0x1DB8))) != ((void *) 0))
  {
    return 0;
  }
  temp_t1 = arg0 + (arg1 * 0x14);
  *((s16 *) (((s8 *) temp_t1) + 0x1D14)) = 0;
  *((s16 *) (((s8 *) temp_t1) + 0x1D16)) = arg2;
  *((s16 *) (((s8 *) temp_t1) + 0x1D18)) = arg3;
  *((s8 *) (((s8 *) temp_t1) + 0x1D1A)) = 7;
  *((s32 *) (((s8 *) temp_t1) + 0x1D24)) = D_00428AB0[D_00447450[arg2][arg3][0]];
  temp_v0_2 = create_character_resource_context(arg2, arg3, arg4, *((s32 *) (arg0 + 0x1350)), 0);
  if (temp_v0_2 != ((void *) 0))
  {
    *((s32 *) (((s8 *) arg0) + 0x1EF8)) = (s32) (*((s32 *) (((s8 *) temp_v0_2) + 0x20)));
    *((u8 **) (((s8 *) temp_v0) + 0x1DB8)) = temp_v0_2;
    *((u16 *) (((s8 *) arg0) + 0x1DB4)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0x1DB4))) | ((1 << arg1) & 0xFFFF));
    return *((s32 *) (((s8 *) arg0) + 0x1EF8));
  }
  return 0;
}

