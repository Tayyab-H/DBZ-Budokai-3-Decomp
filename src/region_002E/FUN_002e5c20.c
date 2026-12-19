#include "m2c_prelude.h"

/* Update the two-player scene selection and schedule its next callback. */

extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern void FUN_002b5fd0(u64, u8);
extern void FUN_002e4030(void *);
extern void FUN_002e4d60(void *);
extern void FUN_002e53b0(void *, u16);
extern s32 acquire_render_record_node(s32, f32);
extern u32 advance_pseudorandom_state(s32);
extern s32 build_render_node_from_source(s32, f32);
typedef struct CollectRenderNode CollectRenderNode;
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern void set_resource_translation_context(u8 *, s32);
extern s16 D_00453490[][2];
extern u8 D_0046F4B8[];
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470838[2];
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern s32 D_004B4B50[];
extern s8 D_004B4B56[];
extern s8 D_004B4B5B[];
extern f32 D_004E0614[];
typedef struct PlayerUnlockProfile {
    u8 reserved[0xA4];
    u16 unlocked;
    u8 rest[0xD680 - 0xA6];
} PlayerUnlockProfile;
extern u8 D_0058F680[];
extern s16 D_005C9ED4[];
extern void FUN_002e5690(u8 *);
extern void FUN_002e5980(u8 *);
extern void FUN_002e5b10(void *);
typedef void (*SceneTick)();
typedef struct SelectionEntry {
    s32 destination;
    s16 channel;
    u8 reserved[6];
} SelectionEntry;

static inline u8 *scene_at_byte_offset(u8 *scene, u32 offset)
{
    /* Scene records use byte offsets in the EE's 32-bit address space. */
    return (u8 *)(offset + (u32)scene);
}

static inline const SelectionEntry *scene_selection_entry(u8 *scene, u32 index)
{
    return (const SelectionEntry *)(scene_at_byte_offset(scene, sizeof(SelectionEntry) * index) + 0x34);
}

void FUN_002e5c20(u8 *arg0)
{
  SceneTick var_v1_2, var_v1_3;

  u8 *temp_a0_2;
  CollectRenderNode *temp_a0_3;
  u8 *temp_a0_4;
  CollectRenderNode *temp_a0_5;
  s8 *new_var;
  unsigned int temp_s0;
  u16 var_s2;
  u16 temp_s0_2;
  u16 var_s1;

  s64 var_v0;

  u16 temp_a1;
  u8 temp_a0_6;

  u8 temp_a1_2;
  u8 temp_a2;
  u8 var_s0;
  s16 selection_code;
  u8 temp_v1;
  u32 var_a3_2;

  u8 *temp_s3;
  u8 *var_a2_2;
  var_s2 = 0;
  var_s1 = 0;
  temp_s3 = *((u8 **) (((s8 *) arg0) + 0x30));
  var_s0 = 0;
  FUN_002e4d60(temp_s3);
  if ((*((u16 *) (((s8 *) temp_s3) + 0xD0))) & 0x80)
  {
    s32 var_t0 = 0;
    s32 *var_a3 = D_00470838;
    PlayerUnlockProfile *var_a2 = (PlayerUnlockProfile *)D_0058F680;
    do
    {
      if (((*var_a3) & 0x7FFF) == 4)
      {
        *D_004B4B50 |= var_a2->unlocked;
      }
      var_t0 += 1;
      var_a2 += 1;
      var_a3 += 1;
    }
    while (var_t0 < 2);
    *(u16 *)(temp_s3 + 0xD4) |= (u16)*D_004B4B50;
    temp_a1 = *((u16 *) (((s8 *) temp_s3) + 0xD4));
    if ((*((u16 *) (((s8 *) temp_s3) + 0xD2))) != temp_a1)
    {
      FUN_002e53b0(temp_s3, temp_a1);
    }
  }
  temp_a2 = *((u8 *) (((s8 *) temp_s3) + 0xCD));
  if (temp_a2 & 1)
  {
    var_s0 |= 1;
    var_s1 |= *D_00492FCE;
    var_s2 |= (u16)(*D_00492FD2 | *D_00493032);
  }
  if (temp_a2 & 2)
  {
    var_s0 |= 2;
    var_s1 |= *D_00493086;
    var_s2 |= (u16)(*D_0049308A | *D_004930EA);
  }
  if ((var_s1 & 0xFFFF) & 1)
  {
    FUN_002b5fd0(0x0082004001000000ULL, var_s0);
    var_s2 = 0;
    var_s1 = 0;
  }
  new_var = (s8 *) temp_s3;
  temp_s0 = var_s1 & 0xFFFF;
  if (temp_s0 & 0x6000)
  {
    FUN_00143f20(0, 0, *D_004E0614);

    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    *D_004B4B56 = (s8) (*((s16 *) (new_var + 0xF0)));
    if ((*((s16 *) (new_var + 0xF0))) == 0xC)
    {
      *(s16 *)(new_var + 0xF0) = *(s16 *)(scene_at_byte_offset(temp_s3,
          sizeof(s16) * (advance_pseudorandom_state(8) % (u32)(*(u8 *)(new_var + 0xF3) - 1))) + 0xD6);
      var_v0 = ((s64) (((long long) ((advance_pseudorandom_state(8) >> 2) & 1)) << 0x30)) >> 0x30;
    }
    else
    {
      if (temp_s0 & 0x4000)
      {
        var_v0 = 0;
      }
      else
      {
        var_v0 = 1;
      }
    }
    selection_code = D_00453490[*(s16 *)(new_var + 0xF0)][(s16)var_v0];
    *D_004B4B5B = (s8)selection_code;
    *D_005C9ED4 = selection_code;
    *((s8 *) (new_var + 0xF4)) = 4;
    *((s32 *) (new_var + 0x10C)) = 0x420C0000;
    temp_a0_2 = *(u8 **)(new_var + 4);
    D_00470704 = temp_a0_2;
    D_0047070C = 0x7000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_2, 0x7000);
    D_00470238 = 0;
    temp_a0_3 = *(CollectRenderNode **)(temp_s3 + 0x14);
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 0);
    }
    *(s32 *)(new_var + 0x14) = build_render_node_from_source(
        *(s32 *)(*(u8 **)(*(u8 **)new_var + 0x14) + 0x10), 0.0f);
    {
      SceneTick callback = FUN_002e5980;
      *(s16 *)(*(u8 **)(new_var + 0x114) + 0x34) = -1;
      *(u8 *)(new_var + 0xCE) = 0;
      if (FUN_002e5980 == 0) callback = 0;
      else callback = FUN_002e5980;
      *(SceneTick *)(arg0 + 0x1C) = callback;
    }
    return;
  }
  if (temp_s0 & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    *((s16 *) (((s8 *) (*((u8 **) (new_var + 0x114)))) + 0x34)) = -1;
    *((s8 *) (new_var + 0xCE)) = 0;
    *((s32 *) (new_var + 0x10C)) = 0x42700000;
    *((s32 *) (new_var + 0x2C)) = 0;
    FUN_002e4030(temp_s3);
    if (FUN_002e5690 == 0) var_v1_2 = 0;
    else var_v1_2 = FUN_002e5690;
    *(SceneTick *)(arg0 + 0x1C) = var_v1_2;
    return;
  }
  if ((temp_s0 & 0x8000) && ((*((s16 *) (new_var + 0xF0))) != 0xC))
  {
    FUN_00143f20(1, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(1, 0, 0xB, 0);
    }

    temp_a1_2 = *((u8 *) (new_var + 0xF3));
    var_a3_2 = 0;
    if ((s32)var_a3_2 < (s32)temp_a1_2)
    {
      var_a2_2 = temp_s3;
      loop_39:
      if ((*((s16 *) (((s8 *) var_a2_2) + 0x38))) == 0xC)
      {
        *((u8 *) (new_var + 0xF2)) = var_a3_2;
        *((s16 *) (new_var + 0xF0)) = 0xC;
        *(s32 *)(new_var + 0xFC) = scene_selection_entry(temp_s3, var_a3_2)->destination;
        *(s32 *)(new_var + 0xF8) = *(s32 *)(new_var + 0xFC);
        *((s32 *) (new_var + 0x100)) = 0;
        *((s32 *) (new_var + 0x108)) = 0;
        *((s8 *) (new_var + 0xF4)) = 2;
        *((s16 *) (((s8 *) (*((u8 **) (new_var + 0x114)))) + 0x34)) = (s16) (*((s16 *) (new_var + 0xF0)));
        *((s8 *) (new_var + 0xCE)) = 0;
        temp_a0_4 = *(u8 **)(new_var + 4);
        D_00470704 = temp_a0_4;
        D_0047070C = 0x7000;
        D_00470708 = 0;
        set_resource_translation_context(temp_a0_4, 0x7000);
        D_00470238 = 0;
        temp_a0_5 = *(CollectRenderNode **)(new_var + 0x20);
        if (temp_a0_5 != 0)
        {
          collect_render_node_graph(temp_a0_5, 0);
        }
        *(s32 *)(new_var + 0x20) = acquire_render_record_node(
            (*(s32 **)(*(u8 **)new_var + 0x1C))[D_0046F4B8[*(s16 *)(new_var + 0xF0)]], 0.0f);
        return;
      }

      var_a3_2 += 1;
      var_a2_2 += 0xC;
      if (((s32) var_a3_2) >= ((s32) temp_a1_2))
      {
        return;
      }
      goto loop_39;
    }
  }
  else
  {
    temp_s0_2 = var_s2 & 0xFFFF;
    if (temp_s0_2 & 0xA0)
    {
      FUN_00143f20(1, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(1, 0, 0xB, 0);
      }
      if (temp_s0_2 & 0x20)
      {
        temp_a0_6 = *((u8 *) (new_var + 0xF2));
        if (((s32) temp_a0_6) < ((*((u8 *) (new_var + 0xF3))) - 1))
        {
          *((s8 *) (new_var + 0xF2)) = (u8) (temp_a0_6 + 1);
        }
        else
        {
          *((u8 *) (new_var + 0xF2)) = 0U;
        }
        *((s32 *) (new_var + 0x100)) = (s32) (*((s32 *) (new_var + 0x104)));
      }
      else
      {
        if (temp_s0_2 & 0x80)
        {
          temp_v1 = *((u8 *) (new_var + 0xF2));
          if (((s32) temp_v1) > 0)
          {
            *((u8 *) (new_var + 0xF2)) = (u8) (temp_v1 - 1);
          }
          else
          {
            *((u8 *) (new_var + 0xF2)) = *((u8 *) (new_var + 0xF3)) - 1;
          }
          *((s32 *) (new_var + 0x100)) = (u32) (-(*((s32 *) (new_var + 0x104))));
        }
      }
      var_v1_3 = FUN_002e5b10;
      *(s16 *)(new_var + 0xF0) = scene_selection_entry(temp_s3, *(u8 *)(new_var + 0xF2))->channel;
      *(s32 *)(new_var + 0xFC) = scene_selection_entry(temp_s3, *(u8 *)(new_var + 0xF2))->destination;
      *((f32 *) (new_var + 0x108)) = 12.0f;
      *((s8 *) (new_var + 0xF4)) = 3;
      if (FUN_002e5b10 == 0) var_v1_3 = 0;
      else var_v1_3 = FUN_002e5b10;
      *(SceneTick *)(arg0 + 0x1C) = var_v1_3;
      *(s16 *)(*(u8 **)(new_var + 0x114) + 0x34) = -1;
      *((u8 *) (new_var + 0xCE)) = 0;
    }
  }
}
