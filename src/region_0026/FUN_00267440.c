#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
s32 FUN_00143f20(s32, s32, f32);
M2C_UNK FUN_001f0810();
M2C_UNK FUN_001f0830();
M2C_UNK FUN_002668f0();
M2C_UNK FUN_00266ac0();
M2C_UNK FUN_00267090();
M2C_UNK FUN_002b5fd0();
void FUN_002c0490(void *, s64);
void cleanup_audio_routes(s32);
s32 get_audio_route_state(s32);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s8);
extern M2C_UNK D_00267420[];
extern M2C_UNK D_00267430[];
typedef struct {
  u32 words[7];
} PreviewAudioFields;

typedef union {
  PreviewAudioFields fields;
  u32 keys[7];
} PreviewAudioOptions;

extern const PreviewAudioOptions D_00452E80[1];
extern const s16 D_0046B3D0[];
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern u8 D_004B4B62[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];

void FUN_00267440(u8 *arg0)
{
  s8 *new_var;
  u8 sp[0x10];
  PreviewAudioOptions sp50;
  PreviewAudioOptions sp30;
  M2C_UNK *var_v1;
  M2C_UNK *var_v1_2;
  s32 temp_a0;
  volatile short new_var2;
  u8 temp_v0;
  u8 temp_v0_2;
  u8 temp_v1;
  s32 var_v0;
  u8 *temp_s0;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  FUN_00267090(temp_s0);
  if (((*D_00492FCE) | (*D_00493086)) & 1)
  {
    FUN_002b5fd0((0x08000000 & 0xFFFFFFFFFFFFFFFF) << 0x20, 3);
  }
  new_var = (s8 *) temp_s0;
  temp_a0 = (*D_00492FCE) | (*D_00493086);
  if (temp_a0 & 0x4000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (*D_004E0614 > 0.0f)
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    FUN_002668f0(temp_s0);
    temp_v0 = *((u8 *) (new_var + 0x96));
    switch (temp_v0)
    {
      case 0:
        FUN_001f0830(6, 0);
        break;

      case 1:
        FUN_001f0830(0xE, 0);
        break;

      case 2:
        FUN_001f0830(0x10, 0);
        break;

      case 3:
        FUN_001f0830(0x13, 0);
        break;

      case 4:
        FUN_001f0830(0x16, 0);
        break;

      case 5:
        FUN_001f0830(0x1C, 0);
        break;

      case 6:
        FUN_001f0830(0x17, 0);
        break;

    }

    cleanup_audio_routes(*((s32 *) (new_var + 0xA4)));
    *D_004B4B62 = *((u8 *) (new_var + 0x96));
    if ((*D_00492FCE) & 0x4008)
    {
      *D_004B4B63 = 0;
    }
    else
    {
      *D_004B4B63 = 1;
    }
    FUN_001f0810(0xA, 0);
    var_v1 = &(*D_00267420);
    if ((&(*D_00267420)) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
    return;
  }
  if (temp_a0 & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (*D_004E0614 > 0.0f)
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    cleanup_audio_routes(*((s32 *) (new_var + 0xA4)));
    FUN_002c0490(*(void **) (new_var + 0x90), -1);
    FUN_00266ac0(temp_s0);
    var_v1_2 = &(*D_00267430);
    if ((&(*D_00267430)) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1_2;
    return;
  }
  if (((*D_00492FD2 | *D_00493032) | (*D_0049308A | *D_004930EA)) & 0x50)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (*D_004E0614 > 0.0f)
    {
      FUN_00143d60(0, 0, 2, 0);
    }
    if (((*D_00492FD2 | *D_00493032) | (*D_0049308A | *D_004930EA)) & 0x10)
    {
      u8 index = *(u8 *) (new_var + 0x96);
      if (index != 0)
        *(u8 *) (new_var + 0x96) = index - 1;
      else
        *(u8 *) (new_var + 0x96) = *(u8 *) (new_var + 0x97) - 1;
    }
    else
    {
      s32 last = *(u8 *) (new_var + 0x97) - 1;
      u8 index = *(u8 *) (new_var + 0x96);
      if (index >= last)
        *(u8 *) (new_var + 0x96) = 0;
      else
        *(u8 *) (new_var + 0x96) = index + 1;
    }
    FUN_002c0490(*(void **) (new_var + 0x90), D_0046B3D0[*(u8 *) (new_var + 0x96)]);
    sp50.fields = D_00452E80[0].fields;
    *(s32 *) (new_var + 0xA4) = request_audio_resource_on_route(1, sp50.keys[*(u8 *) (new_var + 0x96)] | 0x20000, 0);
    set_audio_route_gain(*((s32 *) (new_var + 0xA4)), *D_004E0618);
    set_audio_route_state(*((s32 *) (new_var + 0xA4)), 0);
    *((u8 *) (new_var + 0xA8)) = (u8) ((*((u8 *) (new_var + 0x96))) + 1);
    return;
  }
  if (((*((u8 *) (new_var + 0xA8))) == 0) && (get_audio_route_state(*((s32 *) (new_var + 0xA4))) == 5))
  {
    FUN_002c0490(*(void **) (new_var + 0x90), D_0046B3D0[*(u8 *) (new_var + 0x96)]);
    sp30.fields = D_00452E80[0].fields;
    *(s32 *) (new_var + 0xA4) = request_audio_resource_on_route(1, sp30.keys[*(u8 *) (new_var + 0x96)] | 0x20000, 0);
    set_audio_route_gain(*((s32 *) (new_var + 0xA4)), *D_004E0618);
    set_audio_route_state(*((s32 *) (new_var + 0xA4)), 0);
    *((u8 *) (new_var + 0xA8)) = (u8) ((*((u8 *) (new_var + 0x96))) + 1);
  }
}
