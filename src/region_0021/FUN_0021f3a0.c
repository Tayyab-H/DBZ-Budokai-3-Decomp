#include "m2c_prelude.h"
typedef union Quad { s128 q; float f[4]; } Quad;
void FUN_0021d6c0(s32, float, float);
void FUN_0021f740(void *);
void FUN_00224480(void *);
void FUN_002cfc50(s32);
void emit_tiled_quad_packet(s32, void *, s32, s32, s32, float);
extern Quad D_0044FA50;
extern float D_0044F760[];
extern u8 *D_0046FDFC;
extern u8 *D_00470570;
extern s32 D_0058BB38[];
static inline void draw(float alpha) {
 Quad color = D_0044FA50;
 if (alpha < 0.0f) alpha = 0.0f;
 if (!(alpha <= 1.0f)) alpha = 1.0f;
 color.f[3] *= alpha;
 emit_tiled_quad_packet(0x902, &color, -1, 0x44, 0, 0.0f);
}
void FUN_0021f3a0(u8 *arg0) {
 u8 *s = D_0046FDFC;
 float *table = D_0044F760;
 u8 *p = *(u8 **)(arg0 + 0x30);
 float y, x, a;
 s32 state;
 s32 mode;
 state = *(s8 *)(D_00470570 + 0x8975);
 if (state == 1) FUN_002cfc50(state);
 if (*D_0058BB38 == 0) {
  if (!(*(float *)(p+0x20) < 18000.0f)) draw((*(float *)(p+0x20)-18000.0f)/8.0f);
  return;
 }
 x = 340.0f;
 y = table[2];
 mode = *(s32 *)(p+4);
 switch (mode) {
 case 1:
  if (!(*(s32 *)(s+0xE30)&2)) draw(1.0f);
  FUN_0021d6c0(0,y,340.0f);
  FUN_0021f740(p);
  if (*(s32 *)(s+0xE30)&2) {
   draw(1.0f);
   FUN_00224480(p);
  }
 break;
 default:
  if (mode == 0) a = *(float *)(p+0x1C)/8.0f;
  else a = (8.0f-*(float *)(p+0x1C))/8.0f;
  if (!(*(s32 *)(s+0xE30)&2)) draw(a);
  y *= a;
  x *= a;
  FUN_0021d6c0(0,y,x);
 }
 if (!(*(float *)(p+0x20) < 18000.0f)) draw((*(float *)(p+0x20)-18000.0f)/8.0f);
}
