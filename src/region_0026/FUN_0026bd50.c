#include "m2c_prelude.h"

typedef struct { char data[8]; } Clock;
s32 sceCdReadClock_00119bf0(Clock *clock);
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_001f0830(s32 mode, s32 payload);
void FUN_0026b770(void);
void FUN_0026b880(void);
void FUN_0026fd30(void);
void FUN_0026fe40(void);
void FUN_0027a370(void);
void FUN_0028df20(void);
void FUN_002b5fd0(u64 mask, u8 mode);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(int, char);
extern s32 D_00452EC4[];
extern s32 D_00452EC8[];
extern s32 D_00452ECC[];
extern s32 D_00452ED0[];
extern s32 D_00452ED4[];
extern s32 D_00452ED8[];
extern s32 D_00452EF4[];
extern u8 *D_004707E0;
extern s32 D_00470838[2];
extern Clock D_00470840;
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];
extern void FUN_0026c910(u8 *task);
extern void FUN_0026cb30(u8 *task);
extern void FUN_0026cc30(u8 *task);
extern void FUN_0026cf80(void *task);

static inline void set_preview_track(u8 *track, s32 sequence)
{
  *(s32 *)track = sequence;
  *(s32 *)(track + 8) = 0;
}

static inline void set_preview_transition(u8 *track, s32 sequence)
{
  *(s32 *)track = sequence;
  *(s32 *)(track + 0x10) = 0x31;
  *(s32 *)(track + 8) = 0;
}

static inline void set_preview_pending(u8 *state)
{
  *(s32 *)(state + 0x15C) = 1;
  *(s32 *)(state + 0x158) = 0;
}

static inline void set_preview_audio(u8 *state, s32 selection)
{
  *(s32 *)(state + 0x190) = selection;
  *(s32 *)(state + 0x188) = 0;
}

typedef void (*RawMenuStep)(u8 *);

void FUN_0026bd50(u8 *arg0)
{
  u8 *task_frame = arg0 + 0x30;
  u32 var_v1_7;
  s32 *selected_slot;
  s8 *new_var15;
  s32 temp_s0;
  s32 temp_s0_2;
  s8 *new_var16;
  s32 temp_s0_3;
  s32 temp_s0_4;
  s32 temp_s0_5;
  s32 temp_s0_6;
  s32 temp_s0_7;
  u32 temp_s1;
  s32 temp_v1;
  int new_var4;
  s32 var_s3;
  s32 var_v0;
  u32 last_directions;
  s32 var_v1_8;
  FUN_0026b770();
  FUN_0026b880();
  new_var4 = 0;
  last_directions = (*D_00492FD2) | (*D_00493032);
  var_v1_7 = last_directions | ((*D_0049308A) | (*D_004930EA));
  temp_s1 = (*D_00492FCE) | (*D_00493086);
  var_s3 = *((s32 *) (((s8 *) D_004707E0) + 0x50));

  if (temp_s1 & 0x1000)
  {
    FUN_00143f20(new_var4, new_var4, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    FUN_0028df20();
    set_audio_route_state(1, 1);
    FUN_001f0830(5, new_var4);
    set_preview_track(D_004707E0 + 0x90, 3);
    set_preview_track(D_004707E0 + 0xC0, 9);
    set_preview_track(D_004707E0 + 0xF0, 0x30);

    set_preview_track(D_004707E0 + 0x120, 0xE);
    set_preview_pending(D_004707E0);
    set_preview_track(D_004707E0 + 0x1B0, 0xF);
    *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = -1;
    set_preview_audio(D_004707E0, -1);
    set_preview_track(D_004707E0 + 0x1E0, 0x12);
    ((struct { u8 prefix[0x1C]; void (*frame_callback)(void *); } *)arg0)->frame_callback = (FUN_0026cf80 == 0) ? 0 : FUN_0026cf80;
    return;
  }
  if (temp_s1 & 0x4000)
  {
    sceCdReadClock_00119bf0(&D_00470840);
    switch (var_s3)
    {
      case 0:
      case 1: {


        if ((D_00470838[var_s3] & 0x7FFF) != 4)
      {
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 6, 0);
        }
        if ((D_00470838[var_s3] & 0x7FFF) == 5)
        {
          new_var15 = (s8 *)(D_004707E0 + 0x1B0);
          if (var_s3 + 6 >= 0)
          {
            *((s32 *)(new_var15 + 0x10)) = var_s3 + 6;
          }
          else
          {
            *((s32 *)(new_var15 + 0x10)) = -1;
          }
          new_var16 = (s8 *)D_004707E0;
          temp_v1 = var_s3 + 6;
          set_preview_audio((u8 *)new_var16, temp_v1);
          if (temp_v1 >= new_var4)
          {
            temp_s0 = D_00452ED8[var_s3];
            set_audio_route_gain(1, *D_004E0618);
            set_audio_route_state(1, new_var4);
            request_audio_resource_on_route(1, temp_s0 | 0x20000, new_var4);
          }
        }
        else
        {
          new_var15 = (s8 *) (D_004707E0 + 0x1B0);
          new_var15 = new_var15 + 0x10;
          if (var_s3 + 0xD >= 0)
          {
            *((s32 *) new_var15) = var_s3 + 0xD;
          }
          else
          {
            *((s32 *) new_var15) = -1;
          }
          new_var16 = (s8 *)D_004707E0;
          temp_s0 = var_s3 + 0xD;
          set_preview_audio((u8 *)new_var16, temp_s0);
          if (temp_s0 >= new_var4)
          {
            temp_s0_2 = D_00452EF4[var_s3];
            set_audio_route_gain(1, *D_004E0618);
            set_audio_route_state(1, new_var4);
            request_audio_resource_on_route(1, temp_s0_2 | 0x20000, new_var4);
          }
        }
        return;
      }
        set_audio_route_state(1, 1);
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
        FUN_0028df20();
        *((s8 *) (((s8 *) D_004707E0) + 0x5C)) = new_var4;
        set_preview_track(D_004707E0 + 0xC0, 0xA);
        set_preview_transition(D_004707E0 + 0xF0, 0x32);
        set_preview_track(D_004707E0 + 0x1E0, 0x12);
        *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = -1;
        set_preview_audio(D_004707E0, -1);
        set_preview_track(D_004707E0 + 0x240, 0);
        *(RawMenuStep *)(arg0 + 0x1C) = (FUN_0026cc30 == 0) ? 0 : FUN_0026cc30;
        return;
      }

      case 2:
        if ((D_00470838[0] & 0x7FFF) != 4 || (D_00470838[1] & 0x7FFF) != 4)
        {
      FUN_00143f20(new_var4, new_var4, *D_004E0614);

        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 6, 0);
        }
        *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = 5;
        set_preview_audio(D_004707E0, 5);
        temp_s0_3 = *D_00452ED4;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, new_var4);
        request_audio_resource_on_route(1, temp_s0_3 | 0x20000, new_var4);
        return;
        }
        set_audio_route_state(1, 1);
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 3, 0);
        }
        FUN_0028df20();
        FUN_0027a370();
        set_preview_track(D_004707E0 + 0xC0, 9);
        set_preview_track(D_004707E0 + 0x90, 3);
        set_preview_transition(D_004707E0 + 0xF0, 0x30);
        set_preview_track(D_004707E0 + 0x120, 0xE);
        set_preview_pending(D_004707E0);
        set_preview_track(D_004707E0 + 0x1B0, 0xF);
        *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = -1;
        set_preview_audio(D_004707E0, -1);
        set_preview_track(D_004707E0 + 0x1E0, 0x12);
        *(RawMenuStep *)(arg0 + 0x1C) = (FUN_0026cb30 == 0) ? 0 : FUN_0026cb30;
        return;

      case 3:
        set_audio_route_state(1, 1);
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
        set_preview_pending(D_004707E0);
        *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = -1;
        set_preview_audio(D_004707E0, -1);
        *((s32 *) (((s8 *) D_004707E0) + 0x50)) = var_s3;
        *(s32 *)task_frame = new_var4;
        FUN_0026fe40();
        FUN_0026fd30();
        *(RawMenuStep *)(arg0 + 0x1C) = (FUN_0026c910 == 0) ? 0 : FUN_0026c910;
        return;

    }

  }
  {
    if (temp_s1 & 1)
    {
      FUN_00143f20(new_var4, new_var4, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
      FUN_002b5fd0((0x800041 & 0xFFFFFFFFFFFFFFFF) << 0x20, 3);
      var_v1_7 = new_var4;
    }
    switch (var_v1_7 & 0xF0)
    {
      case 0x10:
        if ((var_s3 / 2) == 1)
      {
        var_s3 -= 2;
      }
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
        break;

      case 0x40:
        var_v0 = var_s3 >> 1;
        if (var_s3 < new_var4)
      {
        var_v0 = ((s32) (var_s3 + 1)) >> 1;
      }
        if (var_v0 == new_var4)
      {
        var_s3 += 2;
      }
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
        break;

      case 0x80:
        var_v1_8 = var_s3 % 2;
        if (var_v1_8 == 1)
      {
        var_s3 -= 1;
      }
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
        break;

      case 0x20:
        if ((var_s3 % 2) == new_var4)
      {
        var_s3 += 1;
      }
        FUN_00143f20(new_var4, new_var4, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
        break;

    }

    {
      selected_slot = (s32 *)(D_004707E0 + 0x50);
      if (*selected_slot == var_s3) return;
      *selected_slot = var_s3;
      switch (var_s3)
      {
        case 0:
          *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = 1;
          set_preview_audio(D_004707E0, 1);
          temp_s0_4 = *D_00452EC4;
          set_audio_route_gain(1, *D_004E0618);
          set_audio_route_state(1, new_var4);
          request_audio_resource_on_route(1, temp_s0_4 | 0x20000, new_var4);
          return;

        case 1:
          *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = 2;
          set_preview_audio(D_004707E0, 2);
          temp_s0_5 = *D_00452EC8;
          set_audio_route_gain(1, *D_004E0618);
          set_audio_route_state(1, new_var4);
          request_audio_resource_on_route(1, temp_s0_5 | 0x20000, new_var4);
          return;

        case 2:
          *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = 3;
          set_preview_audio(D_004707E0, 3);
          temp_s0_6 = *D_00452ECC;
          set_audio_route_gain(1, *D_004E0618);
          set_audio_route_state(1, new_var4);
          request_audio_resource_on_route(1, temp_s0_6 | 0x20000, new_var4);
          return;

        case 3:
          *((s32 *) (((s8 *) D_004707E0) + 0x1C0)) = 4;
          set_preview_audio(D_004707E0, 4);
          temp_s0_7 = *D_00452ED0;
          set_audio_route_gain(1, *D_004E0618);
          set_audio_route_state(1, new_var4);
          request_audio_resource_on_route(1, temp_s0_7 | 0x20000, new_var4);
          break;

      }

    }
  }
}
