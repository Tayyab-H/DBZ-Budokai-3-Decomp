#include "common.h"
typedef struct { s8 preset; s8 alternate; u8 buttons[8]; } SavedControlBank;
typedef struct { s16 initial_cursor[3]; SavedControlBank bank[2]; u8 pad1A[4]; s16 display_x,display_y; u8 pad22[2]; u32 unknown24,unknown28; s16 render_scale; u8 pad2E[2]; s32 output_mode; f32 master_gain,secondary_gain,route_gain; u8 enabled; } Options;
extern Options D_004E05DC;
extern const u8 D_00456B20[][8];
extern const u8 D_00456B30[];
extern void *memcpy_00125740(void *,const void *,u32);
extern void store_render_scalar_scaled_by_255(f32);
extern void update_indexed_flag_mask(s32,s32,s32);
extern void set_audio_route_gain(s32,f32);
extern void set_adpcm_decoder_variant(s32);
extern void call_sif_rpc_operation_0x1c(s32);
extern void adjust_gs_display_origin(s32,s32);
void FUN_002e1bd0(u8 *state)
{
  float unit_gain;
  Options *local = (Options *) (state + 0x2BA9C);
  SavedControlBank *first;
  SavedControlBank *other;
  SavedControlBank *second;
  SavedControlBank *other_second;
  Options *options;
  u8 *saved;
  s32 i;
  f32 scale;
  local->enabled = 1;
  local->initial_cursor[0] = 1;
  options = local;
  local->initial_cursor[2] = -1;
  first = (SavedControlBank *) (state + 0x2BA86);
  local->initial_cursor[1] = 1;
  local->display_x = 0;
  local->display_y = 0;
  other = (SavedControlBank *) (state + 0x2BAA2);
  local->unknown24 = 0;
  local->unknown28 = 0;
  first->preset = 0;
  second = (SavedControlBank *) (state + 0x2BA90);
  first->alternate = 0;
  other->preset = 0;
  other->alternate = 0;
  second->preset = 0;
  other_second = (SavedControlBank *) (state + 0x2BAAC);
  second->alternate = 0;
  other_second->preset = 0;
  other_second->alternate = 0;
  memcpy_00125740(first->buttons, D_00456B20[first->preset], 8);
  memcpy_00125740(state + 0x2BAA4, D_00456B30, 8);
  memcpy_00125740(second->buttons, D_00456B20[second->preset], 8);
  memcpy_00125740(other_second->buttons, D_00456B30, 8);
  scale = 26.0f;
  local->render_scale = (s16) ((s32) scale);
  store_render_scalar_scaled_by_255((f32) local->render_scale);
  local->output_mode = 1;
  options->master_gain = 1.0f;
  i = 0;
  unit_gain = 1.0f;
  options->secondary_gain = unit_gain;
  local->route_gain = 1.0f;
  do
  {
    update_indexed_flag_mask(i, 1, 0);
    ++i;
  }
  while (i < 2);
  local->output_mode = 1;
  saved = (u8 *) (&D_004E05DC);
  set_audio_route_gain(0, *((f32 *) (saved + 0x34)));
  i = 1;
  do
  {
    set_audio_route_gain(i, *((f32 *) (saved + 0x3C)));
    ++i;
  }
  while (i < 4);
  if ((*((s32 *) (saved + 0x30))) == 0)
  {
    set_adpcm_decoder_variant(1);
    call_sif_rpc_operation_0x1c(0);
  }
  else
  {
    set_adpcm_decoder_variant(0);
    call_sif_rpc_operation_0x1c(1);
  }
  {
    const u8 *display = (const u8 *) (&D_004E05DC);
    adjust_gs_display_origin(*((s16 *) (display + 0x1E)), *((s16 *) (display + 0x20)));
  }
}

