#include "m2c_prelude.h"

typedef struct { u8 *p; u32 n; } Arg;
typedef struct { s32 selector; s32 enabled; } PairModeEvent;
void FUN_001a8770(s32, s32);
void FUN_001b05e0(s32, f32, f32);
void FUN_001e9b00(s32, s32, s32, s32, f32, f32);
void FUN_00226030(s32, s32);
void FUN_002470b0(s32, Arg);
void dispatch_character_state_action(void *, s32);
void reset_character_meta_control_state(void *);
extern void *D_00470570;

void begin_character_pair_action_mode(void *request)
{
  u8 **pair = (u8 **)request;
  u8 *state = (u8 *)D_00470570;
  u8 *first;
  u8 *second;
  u8 *src;
  u8 *dst;
  Arg arg;
  /* Retail dispatch scratch has six words; selector 0x2E consumes only the leading pair. */
  s32 event[6];

  first = pair[0];
  *(u8 **)(state + 0x8934) = first;
  second = pair[1];
  *(u8 **)(state + 0x8938) = second;
  reset_character_meta_control_state(0);

  {
    s32 active = 1;
    f32 upper;
    f32 lower;
    *(s8 *)(state + 0x8AB2) = active;
    lower = 0.0f;
    *(s8 *)(state + 0x8AB3) = -1;
    upper = 0.5f;
    *(s32 *)(state + 0x891C) = 0;
    FUN_001b05e0(active, upper, lower);
  }
  *(s8 *)(state + 0x8AAD) = 1;

  dst = first + 0x100;
  src = first + 0x40;
  /* VU0 macro code */
  asm volatile {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }
  dst = second + 0x100;
  src = second + 0x40;
  /* VU0 macro code */
  asm volatile {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }

  *(s16 *)(first + 0xCB4) = 1;
  dispatch_character_state_action(first, 0x1D);
  *(s16 *)(second + 0xCB4) = 0;
  dispatch_character_state_action(second, 0x1D);

  arg.p = first;
  arg.n = 2;
  FUN_002470b0(-1, arg);
  arg.p = second;
  FUN_002470b0(-1, arg);

  FUN_001a8770(2, 0);
  FUN_001e9b00(1, 0x1F, 0, 0, 0.0f, 1.0f);
  {
    s32 code;
    s32 *payload;
    event[0] = -1;
    event[1] = 1;
    code = 0x2E;
    payload = event;
    FUN_00226030(code, (s32)payload);
  }
  FUN_00226030(0x34, 0);
  *(s8 *)(state + 0x8AB9) = 1;
}
