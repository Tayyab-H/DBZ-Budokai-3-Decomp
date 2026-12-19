#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
M2C_UNK FUN_00143f20(s32, s32, f32);
M2C_UNK FUN_00283d00();
M2C_UNK FUN_002b5fd0(u64, s32);
M2C_UNK request_audio_resource_on_route();
extern u8 *D_0047097C;
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern void FUN_003067a0();

void FUN_003068e0(u8 *arg0)
{
  M2C_UNK *callback;
  u32 offset;
  u8 *state;
  u32 pressed;
  u32 buttons;
  u8 *new_var;
  state = D_0047097C;
  offset = (*D_004B4B63) * 0xB8;
  buttons = *((u16 *) (((u8 *) D_00492FCE) + offset));
  pressed = (*((u16 *) (((u8 *) D_00492FD2) + offset))) | (*((u16 *) (((u8 *) D_00493032) + offset)));
  if (buttons & 1)
  {
    FUN_002b5fd0(0x4000040000ULL, 3);
    pressed = 0;
    buttons = 0;
  }
  if (pressed & 0x10)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 2, 0);
    }
    *((s32 *) (state + 0x20)) -= 1;
    if ((*((s32 *) (state + 0x20))) < 0)
    {
      *((s32 *) (state + 0x20)) = (*((s32 *) (state + 0x10))) - 1;
    }
  }
  else
  {
    if (pressed & 0x40)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
      *((s32 *) (state + 0x20)) += 1;
      if ((*((s32 *) (state + 0x20))) >= (*((s32 *) (state + 0x10))))
      {
        *((s32 *) (state + 0x20)) = 0;
      }
    }
  }
  if (buttons & 0x4000)
  {
    FUN_00283d00(0x5000, *((s32 *) (((u8 *) (((*((s32 *) (state + 0x20))) * 4) + ((s32) (new_var = state)))) + 0x14)), 1, 0x11403000);
    *((s32 *) (new_var + 8)) = 0;
    request_audio_resource_on_route(1, 0x21052, 0);
    callback = &FUN_003067a0;
    *((M2C_UNK **)(arg0 + 0x1C)) = (callback == 0) ? 0 : callback;
  }
}



