#include "m2c_prelude.h"
M2C_UNK FUN_002730b0();
s32 FUN_00273330();
M2C_UNK FUN_00273e20();
M2C_UNK FUN_00274120();
M2C_UNK FUN_00283bd0();
M2C_UNK FUN_00283d00();
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_00470808;
extern u8 D_0059CA9D[];
extern void FUN_00274b40();

void FUN_00274c10(u8 *arg0)
{
  u8 *render;
  u8 *state;
  s32 mask;
  u8 *object;
  void (*callback)();
  *((s32 *) (D_00470808 + 0x1D4)) += 1;
  *((s32 *) (D_00470808 + 0x204)) += 1;
  *((s32 *) (D_00470808 + 0x234)) += 1;
  *((s32 *) (D_00470808 + 0x264)) += 1;
  *((s32 *) (D_00470808 + 0x294)) += 1;
  *((s32 *) (D_00470808 + 0x2C4)) += 1;
  *((s32 *) (D_00470808 + 0x3B4)) += 1;
  FUN_00274120();
  *((s32 *) (D_00470808 + 0x2F4)) += 1;
  *((s32 *) (D_00470808 + 0x324)) += 1;
  *((s32 *) (D_00470808 + 0x354)) += 1;
  *((s32 *) (D_00470808 + 0x384)) += 1;
  FUN_00273e20();
  mask = -1;
  render = *((u8 **) (D_00470808 + 0x28));
  state = D_00470808 + 0x2EC;
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_00470808 + 0x2FC))], ((f32) (*((s32 *) (D_00470808 + 0x2F4)))) * D_004703BC);
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (state + 0x14))], ((f32) (*((s32 *) (state + 8)))) * D_004703BC);
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_00470808 + 0x31C))], ((f32) (*((s32 *) (D_00470808 + 0x324)))) * D_004703BC);
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_00470808 + 0x34C))], ((f32) (*((s32 *) (D_00470808 + 0x354)))) * D_004703BC);
  if (mask == 0xFF)
  {
    object = ((u8 **)(D_00470808 + 0x1B8))[*(s32 *)(D_00470808 + 0x68)];
    FUN_00283d00(0x3220, *((s32 *) (object + 4)), 0, 0x11403000);
    FUN_00283bd0((*((u8 *) ((*((s32 *) (object + 4))) + (D_0059CA9D + ((*((s32 *) (D_00470808 + 0x50))) * 0xD680))))) == 1);
    FUN_002730b0(object, FUN_00273330(7, *((s32 *) (D_00470808 + 0x58)), 1));
    callback = &FUN_00274b40;
    *((void (**)()) (arg0 + 0x1C)) = (callback == 0) ? 0 : callback;
  }
}

