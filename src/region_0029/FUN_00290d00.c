#include "m2c_prelude.h"
#include "motion_object.h"

void install_character_transform_resource_context(u8 *);
void lookup_phase_sine_cosine(u32, f32 *, f32 *);
void process_masked_effect_track_set(void *, f32 *, f32);
void store_effect_template_block_index(u32);
extern f32 D_004703BC;
extern u8 *D_004708A4;
extern f32 D_00495718[];
extern f32 D_0049571C[];
extern f32 D_00495720[];
extern f32 D_00495724[];
extern f32 D_00495758[];
extern f32 D_0049575C[];
extern f32 D_00495760[];
extern f32 D_00495764[];
extern u8 *D_005AA604[];
extern f32 D_005AA624[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54], gap at: 0x8. */
typedef struct { u8 pad00[8]; s32 frames; u8 pad0C[4]; } SceneMotionDescriptor;
typedef struct { u8 pad00[0x14]; const SceneMotionDescriptor *descriptors; } SceneMotionGroup;

typedef struct { s32 resource_selector; f32 loop_length; f32 elapsed; f32 effect_elapsed; } SceneActorTimeState;

void FUN_00290d00(void)
{
  u8 *new_var22;
  float new_var16;
  f32 sp6C;
  f32 sp68;
  u8 *temp_v1;
  f32 temp_f0;
  f32 temp_f0_10;
  f32 *new_var24;
  f32 temp_f0_11;
  float new_var18;
  s8 *new_var7;
  s8 *new_var13;
  f32 temp_f0_2;
  f32 temp_f0_3;
  f32 temp_f0_4;
  u8 *new_var20;
  f32 temp_f0_5;
  u8 *new_var30;
  float new_var5;
  f32 temp_f0_6;
  u8 *new_var8;
  s8 *new_var25;
  f32 temp_f0_7;
  f32 temp_f0_8;
  float new_var11;
  f32 *new_var6;
  s8 *new_var9;
  s8 *new_var;
  float new_var2;
  f32 temp_f0_9;
  f32 temp_f1;
  s8 *new_var23;
  f32 temp_f20;
  s8 *new_var27;
  f32 var_f3;
  f32 var_f3_2;
  s8 *new_var14;
  u8 *new_var28[2];
  f32 var_f3_3;
  s8 *new_var15;
  f32 var_f3_4;
  s32 temp_v0_2;
  s32 var_s3;
  u8 **var_s2;
  u8 **var_s1;
  s8 *new_var19;
  f32 *new_var31;
  u8 *temp_v0;
  u8 *var_s0;
  f32 *new_var3;
  s8 *new_var17;
  var_s3 = 0;
  var_s2 = (u8 **) (D_004708A4 + 0x320);
  var_s1 = (u8 **) (D_004708A4 + 0x2EC);
  new_var3 = &sp6C;
  new_var5 = 0.0001f;
  var_s0 = D_004708A4 + 0x354;
  do
  {
    temp_v0 = *var_s2;
    if (temp_v0 != ((void *) 0))
    {
      *((f32 *) (((s8 *) temp_v0) + 0x424)) = (f32) (*((f32 *) (var_s0 + 8)));
      update_motion_parameter_sets((MotionObject *) *var_s2, 0u);
      new_var = ((s8 *) var_s0) + 0xC;
      apply_motion_object_blend((MotionObject *) *var_s2, 0.0f, 1.0f);
      install_character_transform_resource_context(*var_s2);
      temp_v0_2 = *((s32 *) (((s8 *) var_s0) + 0));
      *((f32 *) (var_s0 + 4)) = (f32) (*((s32 *) ((*((u8 **) (*((u8 **) (*var_s2 + (((temp_v0_2 >> 16) - 1) * 4) + 0x46C)) + 0x14))) + ((temp_v0_2 & 0xFFFF) * 16) + 8)));
      *((f32 *) (((s8 *) var_s0) + 8)) = (f32) ((*((f32 *) (((s8 *) var_s0) + 8))) + D_004703BC);
      temp_f1 = *((f32 *) (((s8 *) var_s0) + 4));
      var_f3_2 = *((f32 *) (((s8 *) var_s0) + 8));
      temp_f0 = var_f3_2;
      if (!(temp_f0 < temp_f1))
      {
        ((SceneActorTimeState *) var_s0)->elapsed = temp_f0 - temp_f1;
      }
    }
    if ((*var_s1) != 0)
    {
      store_effect_template_block_index((u32) var_s3);
      if ((*var_s2) != ((void *) 0))
      {
        process_masked_effect_track_set(*var_s1, (f32 *) 0, *((f32 *) (var_s0 + 8)));
      }
      else
      {
        process_masked_effect_track_set(*var_s1, (f32 *) 0, *((f32 *) (var_s0 + 0xC)));
        *((f32 *) (((s8 *) var_s0) + 0xC)) = (f32) ((*((f32 *) (((s8 *) var_s0) + 0xC))) + D_004703BC);
      }
    }
    var_s3 += 1;
    var_s2 += 1;
    var_s0 += 0x10;
    var_s1 += 1;
  }
  while (var_s3 < 0xD);
  temp_f20 = *D_005AA624;
  new_var30 = D_004708A4 + 0x1AB8;
  lookup_phase_sine_cosine(*((u32 *) (*D_005AA604 + 0x11D0)), &sp6C, &sp68);
  new_var14 = (s8 *) D_004708A4;
  new_var6 = (f32 *) (new_var14 + 0x1ABC);
  new_var22 = (u8 *) new_var14;
  new_var31 = new_var6;
  *((f32 *) (new_var14 + 0x1AB8)) = (f32) ((*((f32 *) (new_var14 + 0x1AB8))) + new_var5);
  *((f32 *) (((s8 *) new_var22) + 0x1ABC)) = (f32) ((*(&(*new_var31))) + new_var5);
  new_var13 = new_var14 + 0x1ABC;
  temp_f1 = new_var5 * (sp6C * temp_f20);
  *((f32 *) (new_var14 + 0x1AB8)) = (f32) ((*((f32 *) (new_var14 + 0x1AB8))) - temp_f1);
  *new_var31 = (f32) ((*new_var6) + (new_var5 * (((float) sp68) * temp_f20)));
  temp_v1 = (u8 *) new_var14 + 0x1AB8;
  var_f3 = *(new_var3 = (f32 *) temp_v1);
  new_var30 = D_004708A4 + 0x1AB8;
  new_var16 = 1.0f;
  new_var8 = D_004708A4;
  if (var_f3 < 0.0f)
  {
    do
    {
      var_f3 = *new_var3 + new_var16;
      *new_var3 = var_f3;
    }
    while (var_f3 < 0.0f);
  }
  new_var2 = 1.0f;
  new_var11 = new_var16;
  temp_f1 = 0.0008f;
  if (!(var_f3 < new_var2))
  {
    do
    {
      temp_f0_2 = (*new_var3) - new_var2;
      *new_var3 = temp_f0_2;
    }
    while (temp_f0_2 >= 1.0f);
  }
  var_f3_2 = *((f32 *) (((s8 *) temp_v1) + 4));
  new_var19 = (s8 *) temp_v1;
  new_var25 = (s8 *) temp_v1;
  if (var_f3_2 < 0.0f)
  {
    do
    {
      var_f3_2 = (*((f32 *) (temp_v1 + 4))) + new_var11;
      *((f32 *) (new_var25 + 4)) = var_f3_2;
    }
    while (var_f3_2 < 0.0f);
  }
  if (!(var_f3_2 < new_var2))
  {
    do
    {
      temp_f0_3 = (*((f32 *) (new_var19 + 4))) - new_var2;
      *((f32 *) (new_var25 + 4)) = temp_f0_3;
    }
    while (temp_f0_3 >= 1.0f);
  }
  new_var20 = temp_v1;
  new_var23 = ((s8 *) temp_v1) + 0x24;
  new_var18 = 1.0f;
  new_var17 = new_var25 + 8;
  *((f32 *) (temp_v1 + 8)) += new_var5;
  *((f32 *) (temp_v1 + 0xC)) += new_var5;
  var_f3_4 = 0.0002f * (sp6C * temp_f20);
  *((f32 *) (temp_v1 + 8)) -= var_f3_4;
  new_var28[1] = temp_v1;
  new_var25 = new_var19 + 0x20;
  new_var24 = (f32 *) (temp_v1 + 8);
  new_var15 = new_var25 + 0xC;
  *((f32 *) (temp_v1 + 0xC)) = *((f32 *) (temp_v1 + 0xC)) + (0.0002f * (sp68 * temp_f20));
  var_f3_3 = *((f32 *) (temp_v1 + 8));
  if (var_f3_3 < 0.0f)
  {
    do
    {
      var_f3_3 = *((f32 *) (temp_v1 + 8)) + new_var18;
      *((f32 *) (temp_v1 + 8)) = var_f3_3;
    }
    while (var_f3_3 < 0.0f);
  }
  if (!(var_f3_3 < new_var11))
  {
    do
    {
      temp_f0_4 = *((f32 *) (temp_v1 + 8)) - new_var16;
      *((f32 *) (temp_v1 + 8)) = temp_f0_4;
    }
    while (temp_f0_4 >= 1.0f);
  }
  new_var27 = new_var25;
  var_f3_4 = *((f32 *) (temp_v1 + 0xC));
  if (var_f3_4 < 0.0f)
  {
    do
    {
      var_f3_4 = *((f32 *) (temp_v1 + 0xC)) + new_var2;
      *((f32 *) (temp_v1 + 0xC)) = var_f3_4;
    }
    while (var_f3_4 < 0.0f);
  }
  if (!(var_f3_4 < new_var16))
  {
    do
    {
      temp_f0_5 = *((f32 *) (temp_v1 + 0xC)) - new_var2;
      *((f32 *) (temp_v1 + 0xC)) = temp_f0_5;
    }
    while (temp_f0_5 >= 1.0f);
  }
  *((f32 *) (temp_v1 + 0x10)) += temp_f1;
  *((f32 *) (new_var19 + 0x14)) = (f32) ((*((f32 *) (((s8 *) temp_v1) + 0x14))) + temp_f1);
  new_var7 = new_var27;
  if (!((*((f32 *) (((s8 *) temp_v1) + 0x10))) < new_var2))
  {
    do
    {
      temp_f0_6 = (*((f32 *) (new_var19 + 0x10))) - new_var11;
      *((f32 *) (new_var20 + 0x10)) = temp_f0_6;
    }
    while (temp_f0_6 >= 1.0f);
  }
  if (!((*((f32 *) (temp_v1 + 0x14))) < new_var2))
  {
    do
    {
      temp_f0_7 = (*((f32 *) (temp_v1 + 0x14))) - new_var2;
      *((f32 *) (new_var28[1] + 0x14)) = temp_f0_7;
    }
    while (temp_f0_7 >= 1.0f);
  }
  var_f3_4 = 0.0004f;
  new_var16 = var_f3_4;
  *((f32 *) (((s8 *) temp_v1) + 0x18)) = (f32) ((*((f32 *) (((s8 *) temp_v1) + 0x18))) + var_f3_4);
  *((f32 *) (new_var19 + 0x1C)) = (f32) ((*((f32 *) (((s8 *) temp_v1) + 0x1C))) + new_var16);
  if (!((*((f32 *) (((s8 *) temp_v1) + 0x18))) < new_var2))
  {
    do
    {
      temp_f0_8 = (*((f32 *) (new_var19 + 0x18))) - new_var2;
      *((f32 *) (temp_v1 + 0x18)) = temp_f0_8;
    }
    while (temp_f0_8 >= 1.0f);
  }
  if (!(*((f32 *) (temp_v1 + 0x1C)) < 1.0f))
  {
    do
    {
      temp_f0_9 = *((f32 *) (temp_v1 + 0x1C)) - 1.0f;
      *((f32 *) (temp_v1 + 0x1C)) = temp_f0_9;
    }
    while (temp_f0_9 >= 1.0f);
  }
  switch (*(s8 *) (D_004708A4 + 0x1AB4))
  {
    case 0:
      *((f32 *) (temp_v1 + 0x20)) += 0.001f;
      *((f32 *) (temp_v1 + 0x24)) += 0.0015f;
      if (!(*((f32 *) (temp_v1 + 0x20)) < 1.0f))
      {
        do
        {
          temp_f0_10 = *((f32 *) (temp_v1 + 0x20)) - 1.0f;
          *((f32 *) (temp_v1 + 0x20)) = temp_f0_10;
        }
        while (temp_f0_10 >= 1.0f);
      }
      if (!(*((f32 *) (temp_v1 + 0x24)) < 1.0f))
      {
        do
        {
          temp_f0_11 = *((f32 *) (temp_v1 + 0x24)) - 1.0f;
          *((f32 *) (temp_v1 + 0x24)) = temp_f0_11;
        }
        while (temp_f0_11 >= 1.0f);
      }
      break;
    case 1:
      goto copy_scroll_coordinates;
  }

copy_scroll_coordinates:
  *D_00495718 = *((f32 *) (temp_v1 + 0));
  *D_00495758 = *((f32 *) (temp_v1 + 4));
  *D_0049571C = *((f32 *) (temp_v1 + 8));
  *D_0049575C = *((f32 *) (temp_v1 + 0xC));
  *D_00495720 = *((f32 *) (temp_v1 + 0x10));
  *D_00495760 = *((f32 *) (temp_v1 + 0x14));
  *D_00495724 = *((f32 *) (temp_v1 + 0x18));
  *D_00495764 = *((f32 *) (temp_v1 + 0x1C));
}


















