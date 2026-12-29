#include "m2c_prelude.h"

s32 is_phase_in_window_centered_at_180(s32, f32);

void FUN_001bace0(u8 *arg0)
{
  s8 *state;
  f32 temp_f0;
  f32 temp_f1;
  s32 selector;
  f32 r;
  u8 *bank;
  int banks_offset;
  u8 *animation;
  u8 *frames;
  s32 bank_index;
  s32 frame_index;
  r = 2.5f - (*((f32 *) (arg0 + 0xD4)));
  r = r / 5.0f;
  selector = *((s32 *) (arg0 + 0xC54));
  r = r - 0.2f;
  bank_index = (selector >> 16) - 1;
  state = (s8 *) arg0;
  banks_offset = 0x46c;
  frame_index = selector & 0xffff;
  frames = arg0 + 0xb88;
  animation = *((u8 **) frames);
  bank = *((u8 **) ((animation + banks_offset) + (bank_index * 4)));
  frames = *((u8 **) (bank + 0x14));
  temp_f1 = (f32) *((s32 *) (frames + 8) + frame_index * 4);
  temp_f0 = temp_f1 * r;
  *((f32 *) (state + 0xC58)) = temp_f0;
  if (!(temp_f0 <= temp_f1))
  {
    *((f32 *) (state + 0xC58)) = (f32) (temp_f1 - 1.0f);
  }
  if ((*((f32 *) (arg0 + 0xC58))) < 0.0f)
  {
    *((f32 *) (state + 0xC58)) = 0.0f;
  }
  if (((*((s16 *) (state + 0xCB4))) == 0) && ((*((f32 *) (((s8 *) arg0) + 0xCB8))) <= 2.0f))
  {
    if (is_phase_in_window_centered_at_180(*((s32 *) (((s8 *) arg0) + 0x17AC)), 180.0f) != 0)
    {
      *((s32 *) (((s8 *) arg0) + 0x17BC)) = 0xBE99999A;
      return;
    }
    *((s32 *) (((s8 *) arg0) + 0x17BC)) = 0x3E99999A;
    return;
  }
  *((s32 *) (((s8 *) arg0) + 0x17BC)) = 0;
}



