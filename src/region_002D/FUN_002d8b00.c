#include "m2c_prelude.h"

typedef struct { s32 w[34]; } Blk88;

void FUN_002d2e50(s32);
void FUN_002d8890(void);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern Blk88 D_00456C80;
extern s8 D_004703F4;
extern u8 *D_00470934;
extern f32 D_004E0618[];
extern void FUN_002d8ab0();

void FUN_002d8b00(void)
{
  u8 *s0 = D_00470934;
  f32 inc;
  f32 v;
  Blk88 b;
  FUN_002d8890();
  inc = (D_004703F4 != 3) ? 1.0f : 1.2f;
  *(f32 *)(s0 + 0x388) += inc;
  if (!(*(f32 *)(s0 + 0x388) <= 30.0f))
  {
    *(s32 *)(s0 + 0x388) = 0;
    b = D_00456C80;
    set_audio_route_gain(1, D_004E0618[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, b.w[0] | 0x20000, 0);
    FUN_002d2e50(0);
    *(void **)(s0 + 0x36C) = (void *)FUN_002d8ab0;
  }
}
