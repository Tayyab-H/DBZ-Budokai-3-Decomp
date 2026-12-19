#include "m2c_prelude.h"

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32,s32,f32);
s32 FUN_0026d510(void);
void FUN_0026d530(s32,s32);
typedef struct Args { s32 f[8]; } Args;
void FUN_00272660(Args *arg0);
void FUN_00277310(void);
void FUN_00283bd0(s32);
void FUN_00283d00(s32,s32,s32,s32);
void FUN_002b5fd0(u64 mask, u8 mode);
void request_audio_resource_on_route(s32 route,s32 resource,s32 opts);
typedef struct { char data[8]; } Clock;
s32 sceCdReadClock_00119bf0(Clock *clock);
void set_audio_route_gain(s32 route, f32 gain);
void set_audio_route_state(s32 route, s32 state);
void set_scene_runtime_mode_selection(s32 mode);
extern void D_00279470(u8 *task);
extern s32 D_00453278[];
extern s32 D_00453280[];
extern u8 *D_0047080C;
extern Clock D_00470840;
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];
extern void FUN_00278490(u8 *task);
extern void FUN_00278980(u8 *task);
extern void FUN_00278ca0(u8 *task);
extern void FUN_00278ea0(u8 *task);
extern void FUN_002793c0(void *task);

typedef void (*SelectionCallback)(u8 *task);
typedef void (*SelectionOpaqueCallback)(void *task);

void FUN_002794d0(u8 *arg0)
{
  Args preview;

  s32 temp_a0_2;
  s32 new_var3[2];

  s32 temp_s0_2;
  s32 temp_s0_5;
  s32 temp_v1_3;
  s32 temp_v1_4;
  s32 var_a2;

  u8 *scene;

  u8 *temp_a2;
  u8 *temp_a1_2;

  u8 *temp_s3;
  u32 var_s2;

  s32 temp_s1;

  u8 *temp_s0;
  u8 *temp_s0_3;

  u8 *selection_task;
  u8 *var_a1;
  selection_task = arg0;
  temp_s3 = selection_task + 0x30;

  var_s2 = (D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0]);

  temp_s1 = (*D_00492FCE) | (*D_00493086);
  ++*(u32 *)(D_0047080C + 0xA0);
  ++*(u32 *)(D_0047080C + 0x100);
  ++*(u32 *)(D_0047080C + 0x130);
  ++*(u32 *)(D_0047080C + 0x190);
  ++*(u32 *)(D_0047080C + 0xD0);
  FUN_00277310();
  if (temp_s1 & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 0x15, 0);
    }
    scene = D_0047080C;
    *(s32 *)(scene + 0x1B8) = 5;
    *(s32 *)(scene + 0x1C8) = 0x14;
    *(s32 *)(scene + 0x1CC) = 0x13;
    *(s32 *)(scene + 0x1C0) = 0;
    scene = D_0047080C;
    *(s32 *)(scene + 0x1E8) = 7;
    *(s32 *)(scene + 0x1F0) = 0;
    scene = D_0047080C;
    *(s32 *)(scene + 0x218) = 0x17;
    *(s32 *)(scene + 0x220) = 0;
    scene = D_0047080C;
    *(s32 *)(scene + 0x248) = 0x1A;
    *(s32 *)(scene + 0x250) = 0;
    temp_s0 = D_0047080C + 0xC8;
    *((s32 *) (((s8 *) temp_s0) + 0x10)) = (s32) ((FUN_0026d510() & 0xFF) + 4);
    FUN_0026d530(2, 4);
    temp_s0_2 = D_00453280[FUN_0026d510() & 0xFF];

    set_audio_route_gain(1, D_004E0618[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, temp_s0_2 | 0x20000, 0);
    *((s32 *) (((s8 *) temp_s3) + 8)) = 1;
    *(SelectionCallback *)(temp_s3 + 0x18) = FUN_00278980;
    *(SelectionCallback *)(selection_task + 0x1C) = FUN_00278ea0 == 0 ? 0 : FUN_00278ea0;
    return;

  }
  if (temp_s1 & 0x4000)
  {
    scene = D_0047080C;
    temp_a1_2 = scene + (*(s32 *)(scene + 0x50) * 0x20);
    temp_a2 = temp_a1_2 + 0x58;
    preview.f[0] = 1;
    preview.f[1] = *(s32 *)(scene + 0x50);
    preview.f[2] = *(s32 *)(temp_a1_2 + 0x70);
    preview.f[3] = *(s32 *)(temp_a1_2 + 0x74);
    preview.f[4] = (s32)(temp_a2 + 8);
    preview.f[6] = ((s32 *)(temp_a2 + 8))[*(s32 *)temp_a2];
    preview.f[5] = (s32)temp_a2;
    if (((s32 *)(temp_a2 + 8))[*(s32 *)temp_a2] > 0)
    {
      preview.f[7] = 1;
    }
    else
    {
      preview.f[7] = 0;
    }
    FUN_00272660(&preview);
    *(SelectionCallback *)(selection_task + 0x1C) = D_00279470 == 0 ? 0 : D_00279470;
  }
  scene = D_0047080C;
  temp_s0_3 = scene + (*(s32 *)(scene + 0x50) * 0x20) + 0x58;
  if (temp_s1 & 0x2000)
  {
    if (((s32 *)(temp_s0_3 + 8))[*(s32 *)temp_s0_3] > 0)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
      ((s32 *)(temp_s0_3 + 8))[*(s32 *)temp_s0_3] = 0;
      var_a2 = *(s32 *)(temp_s0_3 + 0);
      if (var_a2 < 3)
      {
        var_a1 = temp_s0_3 + (var_a2 * 4);
        do
        {
          var_a2 += 1;

          *((s32 *) (((s8 *) var_a1) + 8)) = (s32) (*((s32 *) (((s8 *) var_a1) + 0xC)));
          var_a1 += 4;
        }
        while (var_a2 < 3);
      }
      *((s32 *) (((s8 *) temp_s0_3) + 0x14)) = -1;
      *((s32 *) (((s8 *) temp_s0_3) + 4)) = (s32) ((*((s32 *) (((s8 *) temp_s0_3) + 4))) - 1);
    }
    return;
  }

  if (temp_s1 & 0x8000)
  {

    if (((s32 *)(temp_s0_3 + 8))[*(s32 *)temp_s0_3] > 0)
    {
      FUN_00283d00(0x3220, *((s32 *) (((s8 *) (((*(s32 *)temp_s0_3) * 4) + temp_s0_3)) + 8)), 0, 0x11403000);
      FUN_00283bd0(0);
      *(SelectionOpaqueCallback *)(selection_task + 0x1C) = FUN_002793c0 == 0 ? 0 : FUN_002793c0;
    }
    return;
  }

  if (temp_s1 & 8)
  {
    u32 total = 0;
    total += *(u32 *)(scene + 0x5C);
    total += *(u32 *)(scene + 0x7C);
    if (total == 0)
    {
      set_scene_runtime_mode_selection(0);
      *(SelectionCallback *)(selection_task + 0x1C) = FUN_00278ca0 == 0 ? 0 : FUN_00278ca0;
    }
    else
    {
      *(s32 *)(scene + 0x1B8) = 5;
      *(s32 *)(scene + 0x1C8) = 0x14;
      *(s32 *)(scene + 0x1CC) = 0x13;
      *(s32 *)(scene + 0x1C0) = 0;
      scene = D_0047080C;
      *(s32 *)(scene + 0x1E8) = 7;
      *(s32 *)(scene + 0x1F0) = 0;
      scene = D_0047080C;
      *(s32 *)(scene + 0x218) = 0x17;
      *(s32 *)(scene + 0x220) = 0;
      scene = D_0047080C;
      *(s32 *)(scene + 0x248) = 0x1A;
      *(s32 *)(scene + 0x250) = 0;
      temp_s0 = D_0047080C + 0xC8;
      *((s32 *) (((s8 *) temp_s0) + 0x10)) = (s32) ((FUN_0026d510() & 0xFF) + 2);
      FUN_0026d530(2, 2);

      temp_s0_5 = D_00453278[FUN_0026d510() & 0xFF];
      set_audio_route_gain(1, D_004E0618[0]);
      set_audio_route_state(1, 0);
      request_audio_resource_on_route(1, temp_s0_5 | 0x20000, 0);
      *((s32 *) (((s8 *) temp_s3) + 8)) = 1;
      *(SelectionCallback *)(temp_s3 + 0x18) = FUN_00278490;
      *(s32 *)(D_0047080C + 0x54) = 1;
      *(SelectionCallback *)(selection_task + 0x1C) = FUN_00278ea0 == 0 ? 0 : FUN_00278ea0;
      sceCdReadClock_00119bf0(&D_00470840);
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 0x15, 0);
      }
    }
    return;
  }
  if (temp_s1 & 1)
  {
    FUN_002b5fd0((u64)0x804841U << 32, 3);
    var_s2 = 0;
  }
  temp_a0_2 = var_s2 & 0xF0;
  switch (temp_a0_2)
  {
    case 0x10:
      new_var3[0] = (*(s32 *)temp_s0_3) - 1;

      *(s32 *)temp_s0_3 = new_var3[0];
      if (new_var3[0] < 0)
    {
      *(s32 *)temp_s0_3 = 0;
    }
    else
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
    }
      return;

    case 0x40:
      temp_a0_2 = (*(s32 *)temp_s0_3) + 1;
      *(s32 *)temp_s0_3 = temp_a0_2;
      if (temp_a0_2 > (4 - 1))
    {
      *(s32 *)temp_s0_3 = 3;
    }
    else
    {
      new_var3[1] = *((s32 *) (((s8 *) temp_s0_3) + 4));
      if (new_var3[1] < (*(s32 *)temp_s0_3))
      {
        *(s32 *)temp_s0_3 = new_var3[1];
        if (*(s32 *)(temp_s0_3 + 0) < 0)
        {
          *(s32 *)temp_s0_3 = 0;
        }
      }
      else
      {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 2, 0);
        }
      }
    }
      return;

    case 0x80:
      scene = D_0047080C;
      temp_v1_3 = *(s32 *)(scene + 0x50) - 1;
      *(s32 *)(scene + 0x50) = temp_v1_3;
      if (temp_v1_3 < 0)
    {
      *((s32 *) (((s8 *) D_0047080C) + 0x50)) = 0;
    }
    else
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
    }
      return;

    case 0x20:
      scene = D_0047080C;
      temp_v1_4 = *(s32 *)(scene + 0x50) + 1;
      *(s32 *)(scene + 0x50) = temp_v1_4;
      if (temp_v1_4 > (2 - 1))
    {
      *((s32 *) (((s8 *) D_0047080C) + 0x50)) = 1;
    }
    else
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
    }
      return;

  }

}
