#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00222bf0 (.L00223638). */

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
s32 FUN_0021c2e0(s32);
s32 FUN_0021c620(u32);
void FUN_00224680(void *);
u32 FUN_002249b0(void);
void FUN_00224bb0(s8 *);
void *memcpy_00125740(void *, const void *, u32);
extern u8 *D_0046FDFC;
extern u8 *D_00470570;
extern f32 D_00470710;
typedef struct { u8 pad0[0x12]; u16 flags; u8 pad14[0xB8 - 0x14]; } AnimationPreset;
extern AnimationPreset D_00492FC0[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
typedef struct { s8 step; s8 page; s8 confirm; s8 cancel; s8 shortcut; u8 remaining[3]; } AnimationMenuInput;
typedef struct {
    u8 *preview_task;
    s32 stage;
    s16 selection;
    u8 unknown0A[0x1E];
    s32 phase;
    f32 phase_elapsed;
} AnimationMenuSelection;
typedef struct { u8 before_options[0xE48]; s16 selection_kind; } AnimationMenuOptions;
extern s8 D_0058BB30[];
extern s8 D_0058BB31[];
extern s8 D_0058BB32[];
extern s8 D_0058BB33[];
extern s8 D_0058BB34[];
extern s8 D_0058BB36[];
extern s32 D_0058BB38[];
extern void FUN_0021f0e0(u8 *);
extern void FUN_002228f0(u8 *);
typedef void (*AnimationTaskCallback)(u8 *);
typedef struct { u8 header[0x1C]; AnimationTaskCallback frame_callback; } AnimationTaskHeader;
static inline void set_frame_callback(u8 *task, AnimationTaskCallback callback)
{
  ((AnimationTaskHeader *)task)->frame_callback = callback == NULL ? NULL : callback;
}
extern void FUN_00222a90(u8 *);

static inline s32 adjust_skipped_menu_selection(AnimationMenuSelection *menu, const AnimationMenuOptions *options)
{
    s32 changed = 0;
    s16 selected = menu->selection;
    if (selected == 2 && options->selection_kind != 3) {
        changed = 1;
        menu->selection = (s16)(selected - ((const AnimationMenuInput *)D_0058BB30)->step);
    }
    selected = menu->selection;
    if (selected > 2 && selected < 6 &&
        (options->selection_kind == 4 || options->selection_kind == 3)) {
        changed = 1;
        menu->selection -= ((const AnimationMenuInput *)D_0058BB30)->step;
    }
    if (menu->selection < 0) {
        menu->selection = 10;
        changed = 1;
    }
    if (menu->selection >= 11) {
        menu->selection = 0;
        changed = 1;
    }
    return changed;
}

void FUN_00222bf0(u8 *arg0)
{
  s8 *menu_state;
  u8 *temp_s0;
  M2C_UNK *var_v0_10;
  M2C_UNK *var_v0_11;
  M2C_UNK *var_v0_3;
  M2C_UNK *var_v0_4;
  M2C_UNK *var_v0_5;
  int mode_offset;
  M2C_UNK *var_v0_6;
  M2C_UNK *var_v0_7;
  M2C_UNK *var_v0_8;
  M2C_UNK *var_v0_9;
  f32 temp_f1;
  f32 temp_f1_2;
  s16 temp_a0;
  s16 temp_a0_2;
  s16 temp_a1_2;
  u8 temp_v0;
  s16 temp_v0_2;
  s16 temp_v1;
  s8 *menu_bytes;
  void (*pending_callback)();
  s32 var_v0;
  s32 temp_a1;
  s32 temp_s5;
  s32 step_delta, page_delta;
  u8 *options_copy;
  u8 *menu_copy;
  s32 var_t0;
  u8 *temp_s1;
  s8 *temp_s3;
  u8 *var_v0_2;
  temp_s1 = D_0046FDFC;
  var_v0 = *((s16 *) (((s8 *) temp_s1) + 0xE42));
  temp_s0 = arg0 + 0x30;
  if (var_v0 == (-1))
  {
    var_v0 = FUN_0021c2e0(*((s16 *) (((s8 *) temp_s1) + 0xE40)));
  }
  menu_state = (s8 *) temp_s1;
  if (var_v0 == (-1))
  {
    var_v0_2 = (void *) 0;
  }
  else
  {
    var_v0_2 = (u8 *)(u32)FUN_0021c620(var_v0);
  }
  FUN_00224680(temp_s0);
  menu_bytes = (s8 *) temp_s1;
  if ((*((s32 *) (menu_bytes + 0xE30))) & 2)
  {
    u8 *phase_context;
    temp_a1 = ((AnimationMenuSelection *)temp_s0)->phase;
    phase_context = D_0046FDFC;
    switch (temp_a1) {
    case 0:
      temp_f1 = ((AnimationMenuSelection *)temp_s0)->phase_elapsed + D_00470710;
      M2C_FIELD(temp_s0, f32 *, 0x2C) = temp_f1;
      if (!(temp_f1 < 8.0f)) {
        M2C_FIELD(temp_s0, s32 *, 0x28) = 1;
      }
      break;
    case 1:
      break;
    case 2:
      if (!((M2C_FIELD(temp_s0, f32 *, 0x2C) =
             ((AnimationMenuSelection *)temp_s0)->phase_elapsed + D_00470710) < 8.0f)) {
        M2C_FIELD(phase_context, s32 *, 0xE30) &= ~2;
      }
      break;
    }

    *((f32 *) (((s8 *) temp_s0) + 0x20)) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0x20))) + D_00470710);
    return;
  }
  FUN_00224bb0(&(*D_0058BB30));
  FUN_002249b0();
  mode_offset = 0xE4A;
  if ((*D_0058BB36) != 0)
  {
    *((f32 *) (((s8 *) temp_s0) + 0x20)) = (f32) ((*((f32 *) (((s8 *) temp_s0) + 0x20))) + D_00470710);
  }
  else
  {
    *((f32 *) (((s8 *) temp_s0) + 0x20)) = 0.0f;
  }
  if ((*D_0058BB38) != 0)
  {
    if ((*D_0058BB32) != 0)
    {
      temp_a0 = *((s16 *) (((s8 *) temp_s0) + 8));
      switch (temp_a0)
      {
        case 0:
          *((s32 *) (((s8 *) temp_s0) + 4)) = 2;
          *((s16 *) (menu_bytes + 0xE44)) = 0;
          *((s32 *) (((s8 *) temp_s0) + 0x1C)) = 0;
          set_frame_callback(arg0, &FUN_00222a90);
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 5, 0);
        }
          return;

        case 7:
          *((s32 *) (((s8 *) temp_s0) + 4)) = 2;
          *((s16 *) (menu_bytes + 0xE44)) = 1;
          *((s32 *)(temp_s0 + 0x1C)) = 0;
          set_frame_callback(arg0, &FUN_00222a90);
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 0x16, 0);
        }
          return;

        case 8:
          if (var_v0_2 != ((void *) 0))
        {
          if ((*((s32 *) (((s8 *) temp_s0) + 0x18))) != 0)
          {
            *((s32 *) (((s8 *) temp_s0) + 4)) = 3;
            *((s32 *) (((s8 *) temp_s0) + 0x1C)) = 0;
            *((s16 *) (((s8 *) temp_s0) + 0xA)) = 0;
            *((s32 *) (((s8 *) temp_s0) + 0x14)) = (s32) (*((s32 *) (((s8 *) var_v0_2) + 0x1C)));
            M2C_FIELD(temp_s0, f32 *, 0x30) = 400.0f;
            M2C_FIELD(temp_s0, f32 *, 0x34) = 340.0f;
            set_frame_callback(arg0, &FUN_002228f0);
            set_frame_callback(((AnimationMenuSelection *)temp_s0)->preview_task, &FUN_0021f0e0);
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
            {
              FUN_00143d60(0, 0, 0x15, 0);
            }
          }
          else
          {
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
            {
              FUN_00143d60(0, 0, 6, 0);
              var_v0_8 = &FUN_0021f0e0;
            }
          }
          return;
        }
          goto block_65;

        case 9:
          *((s32 *) (((s8 *) temp_s0) + 4)) = 3;
          *((s16 *) (((s8 *) temp_s1) + 0xE44)) = 2;
          *((s16 *) (((s8 *) temp_s0) + 0xA)) = 1;
          set_frame_callback(arg0, &FUN_002228f0);
          set_frame_callback(((AnimationMenuSelection *)temp_s0)->preview_task, &FUN_0021f0e0);
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 0x15, 0);
        }
          return;

        case 10:
          *((s32 *) (((s8 *) temp_s0) + 4)) = 3;
          *((s16 *) (((s8 *) temp_s1) + 0xE44)) = 3;
          *((s16 *) (((s8 *) temp_s0) + 0xA)) = 1;
          set_frame_callback(arg0, &FUN_002228f0);
          set_frame_callback(((AnimationMenuSelection *)temp_s0)->preview_task, &FUN_0021f0e0);
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 0x15, 0);
        }
          return;

        default:
          goto block_65;
      }

    }
    else
    {
      block_65:
      if ((step_delta = ((const AnimationMenuInput *)D_0058BB30)->step) != 0)
      {
        s8 signed_step = (s8)step_delta;
        ((AnimationMenuSelection *)temp_s0)->selection =
            (s16)(((AnimationMenuSelection *)temp_s0)->selection - signed_step);
        while (adjust_skipped_menu_selection((AnimationMenuSelection *)(menu_copy = temp_s0),
                                              (const AnimationMenuOptions *)(options_copy = temp_s1))) {
        }
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 2, 0);
        }
      }

      if ((page_delta = *D_0058BB31) != 0)
      {
        temp_v1 = M2C_FIELD(temp_s0, s16 *, 8);
        switch (temp_v1)
        {
          case 0:
            break;
          case 1:
            *((s16 *) (temp_s1 + 0xE48)) += (s8)page_delta;
            if (((const AnimationMenuOptions *)temp_s1)->selection_kind < 0)
          {
            *((s16 *) (((s8 *) temp_s1) + 0xE48)) = 4;
          }
            if ((*((s16 *) (menu_bytes + 0xE48))) >= 5)
          {
            *((s16 *) (menu_bytes + 0xE48)) = 0;
          }
            temp_s3 = D_00470570;
            temp_a1_2 = *((s16 *) (menu_bytes + 0xE48));
            *((s8 *) (((s8 *) temp_s3) + 0x8977)) = (s8) temp_a1_2;
            temp_s5 = (*((s16 *) (((s8 *) temp_s3) + 0x1BD4))) == (*D_004B4B63);
            if (temp_a1_2 == 4)
          {
            var_t0 = 1 - (*D_004B4B63);
          }
          else
          {
            var_t0 = -1;
          }
            if ((0 - 1) < var_t0)
          {
            memcpy_00125740(temp_s3 + temp_s5 * 0x2020 + 0x272C, &D_00492FC0[var_t0], 0xB8);
          }
            ((s16 *) (temp_s3 + 0x1BD4))[temp_s5 * 0x1010] = (s16)var_t0;
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 2, 0);
          }
            break;

          case 2:
            M2C_FIELD(temp_s1, s16 *, 0xE4A) += (s8)page_delta;
            if ((*((s16 *) (((s8 *) temp_s1) + 0xE4A))) < 0)
          {
            *((s16 *) (menu_bytes + 0xE4A)) = 4;
          }
            if ((*((s16 *) (menu_bytes + 0xE4A))) >= 5)
          {
            *((s16 *) (menu_bytes + mode_offset)) = 0;
          }
            *((s8 *) (((s8 *) D_00470570) + 0x8978)) = (s8) (*((s16 *) (menu_bytes + 0xE4A)));
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 2, 0);
          }
            break;

          case 3:
            M2C_FIELD(temp_s1, s16 *, 0xE4C) += (s8)page_delta;
            if ((*((s16 *) (((s8 *) temp_s1) + 0xE4C))) < 0)
          {
            *((s16 *) (temp_s1 + 0xE4C)) = 2;
          }
            if (*((s16 *) (temp_s1 + 0xE4C)) >= 3) {
              *((s16 *) (temp_s1 + 0xE4C)) = 0;
            }
            M2C_FIELD(D_00470570, s8 *, 0x8979) = (s8)*((s16 *) (temp_s1 + 0xE4C));
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 2, 0);
          }
            break;
            break;

          menu_state = (s8 *) temp_s1;
          case 4:
            *((s16 *) (((s8 *) temp_s1) + 0xE4E)) = (s16) ((*((s16 *) (((s8 *) temp_s1) + 0xE4E))) ^ 1);
            *((s8 *) (((s8 *) D_00470570) + 0x897A)) = (s8) (*((s16 *) (((s8 *) temp_s1) + 0xE4E)));
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 2, 0);
          }
            break;

          case 5:
            *((s16 *) (((s8 *) temp_s1) + 0xE50)) = (s16) ((*((s16 *) (((s8 *) temp_s1) + 0xE50))) ^ 1);
            *((s8 *) (((s8 *) D_00470570) + 0x897B)) = (s8) (*((s16 *) (((s8 *) temp_s1) + 0xE50)));
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 2, 0);
          }
            break;

          case 6:
            M2C_FIELD(temp_s1, s16 *, 0xE52) += (s8)page_delta;
            if ((*((s16 *) (((s8 *) temp_s1) + 0xE52))) < 0)
          {
            *((s16 *) (menu_state + 0xE52)) = 3;
          }
            if ((*((s16 *) (temp_s1 + 0xE52))) >= 4)
          {
            *((s16 *) (temp_s1 + 0xE52)) = 0;
          }
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 2, 0);
          }
            break;

        }

      }
      if ((*D_0058BB33) == 0)
      {
        if ((*D_0058BB34) != 0)
        {
          goto block_125;
        }
      }
      else
      {
        block_125:
        *((s32 *) (((s8 *) temp_s0) + 4)) = 2;

        *((s16 *) (((s8 *) temp_s1) + 0xE44)) = 0;
        *((s32 *) (((s8 *) temp_s0) + 0x1C)) = 0;
        set_frame_callback(arg0, &FUN_00222a90);
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 5, 0);
        }
      }
    }
  }
}











