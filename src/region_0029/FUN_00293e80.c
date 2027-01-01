#include "m2c_prelude.h"

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
long FUN_00144050(s32, s32, s32, s32, f32, f32, f32);
s32 FUN_00144370(s32, s32, s32, s32);
M2C_UNK FUN_0028ebf0();
void FUN_0028ee90(void *, void *, void *, void *, void *, s32, s32, s32);
M2C_UNK FUN_002919b0();
M2C_UNK FUN_00291bf0();
void FUN_002922c0(u8 *);
void FUN_0029ac30(void);
M2C_UNK FUN_0029ace0();
void FUN_002a94b0(s32);
void FUN_002b5fd0(s64, s32);
M2C_UNK FUN_002bf000();
M2C_UNK FUN_002bfc00();
f32 MEM_CopySq_0011f680(f32,f32);
M2C_UNK begin_fade_increment_with_callbacks();
M2C_UNK collect_render_node_graph();
f32 distance_between_xyz_points(const f32 *,const f32 *);
M2C_UNK memset_001258f8();
f32 normalize_vector3_in_place(f32 *);
M2C_UNK retire_tcb_record();
extern f32 D_004703BC;
extern u16 D_00492FCE[];
extern s8 D_00492FD8[];
extern s8 D_00492FD9[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern M2C_UNK D_005AA550[];
extern M2C_UNK D_005AA5A0[];
extern s32 D_005AA5BC[];
extern M2C_UNK D_005AA5CC[];
extern M2C_UNK D_005AA5D8[];
extern M2C_UNK D_005AA5E4[];
extern s32 D_005AA5F4[];
extern u8 *D_005AA604[];
extern u8 *D_005AA60C[];
extern s32 D_005AA610[];
extern f32 D_005AA614[];
extern f32 D_005AA618[];
extern f32 D_005AA61C[];
extern s32 D_005AA628[];
extern s32 D_005AA62C[];
extern s32 *D_005AA638[];
extern s32 D_005AA664[];
extern s32 D_005AA668[];
extern u8 *D_005AA734[];
extern s32 *D_005AB340[];
extern M2C_UNK D_005AB350[];
extern s32 D_005AB360[];
extern s32 D_005AB364[];
extern void FUN_002918a0();
extern void FUN_00292ff0();
extern void advance_hyper_control_transition_after_fade();
extern void render_hyper_control_transition_frame();

typedef union { s128 raw; struct { u32 head; s16 direction; u8 tail[10]; } layout; } HyperGraphParams;
extern const HyperGraphParams D_00453DD0[];

typedef union { u128 aligned; f32 f[4]; } PhaseVector;
typedef struct { u8 pad[8]; s32 duration; u8 tail[4]; } PhaseEntry;
typedef void (*PhaseCallback)(void);
typedef struct { u8 pad00[0x10]; s32 type; s32 argument; u8 pad18[0x18]; } HyperNoticeRequest;

void FUN_00293e80(u8 *arg0)
{
  HyperGraphParams sp90;
  HyperNoticeRequest request;
  s64 event_mask;
  PhaseVector near_delta;
  PhaseVector far_delta;
  s32 **record_slot;
  PhaseCallback var_a0_3;
  PhaseCallback var_v1;
  s32 *temp_s1;
  s32 temp_a0;
  s32 var_s0;
  s32 var_s0_2;
  float axis_ratio;
  s8 temp_v0;
  PhaseCallback var_v0_3;
  s32 controller_port;
  const u16 *buttons_address;
  const s8 *axis_address;
  s32 temp_a2;
  controller_port = *D_004B4B63;
  temp_a0 = controller_port * 0xB8;
  buttons_address = (const u16 *)((const u8 *)D_00492FCE + temp_a0);
  axis_address = D_00492FD8 + temp_a0;
  temp_v0 = *axis_address;
  var_s0 = *buttons_address;
  if (temp_v0 > 32)
  {
    temp_a0 = temp_v0 - 32;
  }
  else if (temp_v0 < -32)
  {
    temp_a0 = temp_v0 + 32;
  }
  else
  {
    temp_a0 = 0;
  }
  axis_ratio = ((f32) temp_a0) / 96.0f;
  temp_v0 = D_00492FD9[controller_port * 0xB8];
  if (temp_v0 > 32)
  {
    temp_a0 = temp_v0 - 32;
  }
  else if (temp_v0 < -32)
  {
    temp_a0 = temp_v0 + 32;
  }
  else
  {
    temp_a0 = 0;
  }
  {
    f32 pitch_change = (f32)temp_a0 / 96.0f;
    u32 yaw_offset;
    s16 pitch;
    s32 phase_delta = (s32)((192.0f * axis_ratio) * D_004703BC);
    *((u32 *) (D_005AA604[0] + 0x11D0)) = ((*((u32 *) (D_005AA604[0] + 0x11D0))) - ((u32) phase_delta)) & 0xFFFFu;
    yaw_offset = (u32)*D_005AA664 - (u32)phase_delta;
    *D_005AA664 = yaw_offset & 0xFFFFu;
    *D_005AA664 = (u16)(s16)(((s32)*(s16 *)D_005AA664 * 15) >> 4);
    *D_005AA668 = ((u32) (*D_005AA668)) + ((u32) ((s32) ((96.0f * pitch_change) * D_004703BC)));
    *D_005AA668 = *(u16 *)D_005AA668;
    pitch = *(s16 *)D_005AA668;
    if (pitch < -0x1400)
      *D_005AA668 = 0xEC00;
    else if (pitch > 0xC00)
      *D_005AA668 = 0xC00;
  }
  FUN_002922c0(D_005AA604[0]);
  FUN_002bf000(&(*D_005AA550));
  if (D_005AA734[0] == ((void *) 0))
  {
    if (D_005AB340[0] != ((void *) 0))
    {
      if ((*D_005AA5F4) != 0)
      {
        collect_render_node_graph(*D_005AA5F4, 1);
        *D_005AA5F4 = 0;
      }
      if ((*D_005AA5BC) != 0)
      {
        retire_tcb_record(*D_005AA5BC);
        *D_005AA5BC = 0;
      }
      D_005AB340[0] = (void *) 0;
      FUN_00144370(1, 0x11122234, 0, *D_005AB364);
    }
    if ((*D_005AA62C) != (-1))
    {
      FUN_0029ac30();
      *D_005AA62C = -1;
    }
  }
  else
  {
    if ((*((s32 **) (((s8 *) D_005AA734[0]) + 0x20))) != D_005AB340[0])
    {
      if (D_005AA734[0] != ((void *) 0))
      {
        sp90 = D_00453DD0[0];
        if (*(s8 *) (D_005AA604[0] + 0x11E6) != 0)
        {
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00144370(1, 0x11122234, 0, *D_005AB364);
            FUN_00144050(1, 0x11122234, 0, 6, *D_004E0614, 0.0f, 0.0f);
            *D_005AB364 = 6;
          }
          FUN_00143f20(1, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 0x10, 0);
          }
          FUN_00143f20(1, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 7, 0);
          }
        }
        else
        {
          FUN_00143f20(1, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 5, 0);
          }
          FUN_00143f20(1, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 7, 0);
          }
        }
        if (*(s8 *) (D_005AA604[0] + 0x11E6) != 0)
        {
          sp90.layout.direction = -0x8000;
        }
        FUN_0028ee90(D_005AA5A0, D_005AA5CC, D_005AA5D8, D_005AA5E4, &sp90, 0x9200, 0x20000, 0x300000);
        FUN_0028ebf0(*D_005AA5BC, 0, &(*D_005AB350));
        record_slot = (s32 **)((u8 *)D_005AA734[0] + 0x20);
        D_005AB340[0] = *record_slot;
        temp_s1 = *record_slot;
        temp_a2 = *((s32 *) (((s8 *) temp_s1) + 8));
        if (temp_a2 == -1)
        {
          FUN_0029ac30();
          *D_005AA62C = -1;
        }
        else if (*D_005AA62C != temp_a2)
        {
          FUN_0029ace0(0x9300, 0x20000, temp_a2);
          *D_005AA62C = *(s32 *)((u8 *)temp_s1 + 8);
        }
      }
      else
      {
        if ((*D_005AA5F4) != 0)
        {
          collect_render_node_graph(*D_005AA5F4, 1);
          *D_005AA5F4 = 0;
        }
        if ((*D_005AA5BC) != 0)
        {
          retire_tcb_record(*D_005AA5BC);
          *D_005AA5BC = 0;
        }
        D_005AB340[0] = (void *)0;
        if (*D_005AA62C != -1)
        {
          FUN_0029ac30();
          ;

          *D_005AA62C = -1;

        }
      }
    }
  }
  if (D_005AA734[0] != 0)
  {
    const u8 *in = D_005AA734[0];
    u8 *out = (u8 *)D_005AB350;
    /* VU0 macro code */
    asm volatile { lqc2 vf1,0(in)
                   sqc2 vf1,0(out) }
  }

  FUN_00291bf0();
  if (var_s0 & 1)
  {
    event_mask = (s64) 0x0004004000007000ULL;
    FUN_002b5fd0(event_mask, (s32) ((u8) (1u << ((u32) (*D_004B4B63)))));
    return;
  }
  if (var_s0 & 0x1800)
  {
    var_s0 = 0;
    goto lg1_0_test;
lg1_0_body:
    {
      FUN_00144370(1, 0x11122233 + var_s0, 0, D_005AB360[var_s0]);
    }
lg1_0_next:
    ++var_s0;
lg1_0_test:
    if (var_s0 < 8) goto lg1_0_body;
lg1_0_end:;

    FUN_002919b0();
    if (advance_hyper_control_transition_after_fade == 0) var_v1 = 0;
    else var_v1 = advance_hyper_control_transition_after_fade;
    *(PhaseCallback *)(arg0 + 0x1C) = var_v1;
    return;
  }
  if (var_s0 & 0x4000)
  {
    temp_s1 = D_005AB340[0];
    var_s0_2 = 0;
    if (temp_s1 != ((void *) 0))
    {
      var_s0_2 = 0;
      goto lg0_1_test;
lg0_1_body:
      {
        FUN_00144370(1, 0x11122233 + var_s0_2, 0, D_005AB360[var_s0_2]);
      }
lg0_1_next:
      ++var_s0_2;
lg0_1_test:
      if (var_s0_2 < 8) goto lg0_1_body;
lg0_1_end:;

      FUN_002919b0();
      D_005AA638[0] = temp_s1;
      if (distance_between_xyz_points((const f32 *) (((u8 *) temp_s1) + 0x10), (const f32 *) (D_005AA604[0] + 0x11C0)) < 1500.0f)
      {
        f32 angle;
        f32 duration;
        s32 phase;
        PhaseEntry *table;
        s32 bank;
        s32 action;
        {
          const f32 *b = (const f32 *)(D_005AA604[0] + 0x11C0);
          f32 *out = near_delta.f;
          const f32 *a = (const f32 *) (((u8 *) temp_s1) + 0x10);
          /* VU0 macro code */
          asm volatile { lqc2 vf1,0(a)
                         lqc2 vf2,0(b)
                         vsub.xyz vf1,vf1,vf2
                         sqc2 vf1,0(out) }
        }
        near_delta.f[1] = 0.0f;
        near_delta.f[0] = -near_delta.f[0];
        near_delta.f[2] = -near_delta.f[2];
        normalize_vector3_in_place(near_delta.f);
        angle = MEM_CopySq_0011f680(near_delta.f[0], near_delta.f[2]);
        phase = (s16)(s32)((32768.0f * angle) / 3.1415927f);
        *D_005AA664 += phase - (*((s32 *) (D_005AA604[0] + 0x11D0)));
        *((s32 *) (D_005AA604[0] + 0x11D0)) = phase;
        bank = 0;
        action = 7;
        *D_005AA610 = 0x10007;
        *D_005AA618 = 0.0f;
        table = *(PhaseEntry **)(((u8 **)(D_005AA60C[0] + 0x46C))[bank] + 0x14);
        duration = (f32)table[action].duration;
        *D_005AA61C = 5.0f;
        *D_005AA614 = duration;
        FUN_00143f20(1, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
          FUN_00143d60(1, 0, 9, 0);
        FUN_002a94b0(*temp_s1);
        begin_fade_increment_with_callbacks(0xA, FUN_002918a0, 0);
        *D_005AA628 = 7;
        if (FUN_00292ff0 == 0) var_a0_3 = 0;
        else var_a0_3 = FUN_00292ff0;
        *(PhaseCallback *)(arg0 + 0x1C) = var_a0_3;
      }
      else
      {
        f32 angle;
        f32 duration;
        s32 phase;
        PhaseEntry *table;
        s32 bank;
        s32 action;
        {
          const f32 *b = (const f32 *)(D_005AA604[0] + 0x11C0);
          f32 *out = far_delta.f;
          const f32 *a = (const f32 *) (((u8 *) temp_s1) + 0x10);
          /* VU0 macro code */
          asm volatile { lqc2 vf1,0(a)
                         lqc2 vf2,0(b)
                         vsub.xyz vf1,vf1,vf2
                         sqc2 vf1,0(out) }
        }
        far_delta.f[1] = 0.0f;
        far_delta.f[0] = -far_delta.f[0];
        far_delta.f[2] = -far_delta.f[2];
        normalize_vector3_in_place(far_delta.f);
        angle = MEM_CopySq_0011f680(far_delta.f[0], far_delta.f[2]);
        phase = (s16)(s32)((32768.0f * angle) / 3.1415927f);
        *D_005AA664 += phase - (*((s32 *) (D_005AA604[0] + 0x11D0)));
        *((s32 *) (0x11D0 + D_005AA604[0])) = phase;
        bank = 0;
        action = 5;
        *D_005AA610 = 0x10005;
        *D_005AA618 = 0.0f;
        table = *(PhaseEntry **)(((u8 **)(D_005AA60C[0] + 0x46C))[bank] + 0x14);
        duration = (f32)table[action].duration;
        *D_005AA61C = 5.0f;
        *D_005AA614 = duration;
        FUN_002a94b0(*temp_s1);
        if (render_hyper_control_transition_frame == 0) var_v0_3 = 0;
        else var_v0_3 = render_hyper_control_transition_frame;
        *(PhaseCallback *)(arg0 + 0x1C) = var_v0_3;
        memset_001258f8(&request, 0, sizeof(request));
        request.type = 5;
        request.argument = 0;
        FUN_002bfc00(&request);
      }
      return;
    }
  }
}






















