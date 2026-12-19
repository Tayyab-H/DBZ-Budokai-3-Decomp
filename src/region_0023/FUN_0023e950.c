#include "m2c_prelude.h"
s32 FUN_0021c3d0(s32);
u8 *FUN_0021c660(s32);
u8 *FUN_0021c620(s32);
void sample_render_track_c_from_segment_chain(s32, void *, s32, f32);
void sample_render_track_b_from_segment_chain(s32, void *, s32, f32);
void sample_render_track_d_from_segment_chain(s32, void *, s32, f32);
extern s32 D_0046AC40[], D_0046AC44[], D_0046AC4C[], D_0046AC50[];
#define D_0046AC40 (*D_0046AC40)
#define D_0046AC44 (*D_0046AC44)
#define D_0046AC4C (*D_0046AC4C)
#define D_0046AC50 (*D_0046AC50)
extern u8 *D_0046FDFC;
extern f32 D_00470710;
extern u8 D_0058BF70[], D_0058C040[];
#define TABLE (*(s32 **)(*(u8 **)(base + 0xE9C) + 0x1C))
void FUN_0023e950(s32 arg0) {
 u8 *base;
 s32 obj;
 u8 *info;
 u8 *state;
 s32 offset;
 u8 *out;
 s32 *result;
 f32 time;
 base = D_0046FDFC;
 obj = FUN_0021c3d0(arg0);
 info = FUN_0021c660(obj);
 state = FUN_0021c620(obj);
 offset = arg0 * 0x60;
 out = D_0058BF70 + offset + 0x90;
 if (*(s32 *)state & 0x80) {
  time = *(f32 *)(state + 0x30);
  if (time <= 50.0f)
   sample_render_track_c_from_segment_chain(TABLE[arg0 + 10], out, -1, time);
  else
   sample_render_track_c_from_segment_chain(TABLE[arg0 + 12], out, -1, time - 50.0f);
  sample_render_track_b_from_segment_chain(TABLE[D_0046AC40 + arg0], out + 0x40, -1, 0.0f);
 } else if (*(s32 *)state & 0x1000) {
  sample_render_track_c_from_segment_chain(TABLE[D_0046AC44 + arg0], out, -1, *(f32 *)(state + 0x24));
  sample_render_track_b_from_segment_chain(TABLE[D_0046AC44 + arg0], out + 0x40, -1, *(f32 *)(state + 0x24));
 } else {
  sample_render_track_c_from_segment_chain(TABLE[D_0046AC40 + arg0], out, 0, 0.0f);
  sample_render_track_b_from_segment_chain(TABLE[D_0046AC40 + arg0], out + 0x40, 0, 0.0f);
 }
 result = (s32 *)(D_0058C040 + offset);
 *result = *(s16 *)(info + 2);
 if (*(s32 *)state & 0x80) {
  time = *(f32 *)(state + 0x30);
  if (time <= 50.0f)
   sample_render_track_d_from_segment_chain(TABLE[arg0 + 10], out + 0x20, -1, time);
  else
   sample_render_track_d_from_segment_chain(TABLE[arg0 + 12], out + 0x20, -1, time - 50.0f);
 } else if (*(s32 *)state & 0x10) {
  time = *(f32 *)(state + 0x40) + D_00470710;
  *(f32 *)(state + 0x40) = time;
  if (!(time < 27.0f)) {
   *(s32 *)state ^= 0x10;
   *(f32 *)(state + 0x40) = 0.0f;
   sample_render_track_d_from_segment_chain(TABLE[D_0046AC40 + arg0], out + 0x20, 0, 0.0f);
  } else if (!(time < 10.0f)) {
   sample_render_track_d_from_segment_chain(TABLE[D_0046AC50 + arg0], out + 0x20, -1, time - 10.0f);
  } else {
   sample_render_track_d_from_segment_chain(TABLE[D_0046AC4C + arg0], out + 0x20, -1, time);
   *result = *(s32 *)(state + 0x10);
  }
 } else {
  sample_render_track_d_from_segment_chain(TABLE[D_0046AC40 + arg0], out + 0x20, 0, 0.0f);
 }
}
