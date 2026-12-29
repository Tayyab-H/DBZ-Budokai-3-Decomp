#include "m2c_prelude.h"

/* Advance the asynchronous hyper-control scene handoff. */

s32 FUN_00143d60(s32,s32,s32,s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_001f0820(void);
void FUN_0028eb40(void *,s32,void *,s32);
void FUN_00291390(s32);
void FUN_0029a8f0(void);
void FUN_0029aac0(s32,s32,s8);
void FUN_0029ae60(s32,s32,s8);
void FUN_0029b000(s32);
s32 FUN_002a8ca0(s32);
void FUN_002bd660(s32,s32);
typedef struct SceneSettings SceneSettings;
void FUN_002bd6b0(const SceneSettings *, s32);
void FUN_002bfd90(void);
s32 FUN_002bfee0(s32,s32,s32);
void begin_fade_decrement_with_callbacks(s32, s32, s32);
s32 call_sif_rpc_operation_0x14(s32);
s32 call_sif_rpc_operation_0x21(s32);
void cleanup_audio_routes(s32);
typedef struct CharacterResourceContext CharacterResourceContext;
CharacterResourceContext *create_character_resource_context(s32,s32,s32,s32,s32);
struct HyperControlConditionRecord;
u32 evaluate_hyper_control_condition_record(const struct HyperControlConditionRecord *);
s32 is_hyper_control_transition_pending(void);
u8 *queue_file_read_by_id(s32,s32,s32);
void release_character_resource_context(CharacterResourceContext *);
s32 request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_render_source_vector(s32);
void thunk_FUN_0028f830(void);
void update_hyper_control_condition_result_cache(u32, u32);
extern s32 D_00453980[][5];
extern s32 D_00453C80[];
extern s32 D_00453D20[];
typedef struct HyperRenderVector { u128 words; } HyperRenderVector;
extern const HyperRenderVector D_00453DF0;
extern s32 D_0046FD80;
extern s32 D_004708B0;
extern f32 D_004E0610[];
extern f32 D_004E0614[];

typedef struct { u32 word[35]; } ResourceTable;
struct SceneSettings {
    s8 mode, first, secondary, second;
    s8 option, flags[7];
    u32 scene_resource;
    s32 pending_state;
    const ResourceTable *resource_table;
    s32 conditions[7];
};
extern s8 D_00511450[];
extern s32 D_005AA558[];
extern s32 D_005AA55C[];
extern s32 D_005AA560[];
extern s32 D_005AA564[];
extern s32 D_005AA568[];
extern u8 *D_005AA604[];
#define SCENE_STATE (D_005AA604[0])
extern s32 D_005AA608[];
extern s32 D_005AA60C[];
extern s32 D_005AA610[];
extern f32 D_005AA614[];
extern s32 D_005AA618[];
extern s32 D_005AA61C[];
extern s32 D_005AA628[];
extern s32 D_005AA630[];
extern s32 D_005AA63C[];
extern s32 D_005AA640[];
extern s32 D_005AA644[];
typedef void (*HyperTransitionCallback)(void *);
extern void FUN_00295300(void *);
extern void FUN_00297c60(void *);
extern void advance_hyper_control_scene_setup(void *);

void advance_hyper_control_scene_transition(void *arg0)
{
  SceneSettings settings;
  s8 *scene_state;
  HyperTransitionCallback var_v1;
  s8 *scene_bytes;
  s32 var_s1;
  s32 var_s0;
  s32 var_s0_2;
  u8 *temp_s0;
    u8 **record_ptr;
    s32 *context_slot;
  if (is_hyper_control_transition_pending() != 0)
  {
    D_004708B0 = 0;
    return;
  }
  if (D_004708B0 == 0)
  {
    D_004708B0 = 1;
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    FUN_0028eb40(arg0, 0xA, 0, 0);
    return;
  }
  var_s1 = 0;
  var_s0 = 0;
  do
  {
    u32 resolved = evaluate_hyper_control_condition_record((const struct HyperControlConditionRecord *)(SCENE_STATE + var_s0 + 0x80));
    update_hyper_control_condition_result_cache(*(const u32 *)(SCENE_STATE + var_s0 + 0x80), resolved);
    var_s1 += 1;
    var_s0 += 0x40;
  }
  while (var_s1 < 0x40);
  switch (*D_005AA640)
  {
    case 9:
      FUN_001f0820();
      *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (void *) 0;
      return;

    case 11:
      FUN_001f0820();
      *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (void *) 0;
      return;

    case 12:
      FUN_001f0820();
      *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (void *) 0;
      return;

    case 6:
      FUN_001f0820();
      *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = (void *) 0;
      return;

    default:
      if ((*D_005AA63C) != 0)
    {
      const s8 *context = (const s8 *)SCENE_STATE;
      s8 *slots = settings.flags;
      settings.mode = *D_00511450;
      settings.first = context[0x11E1];
      settings.secondary = context[0x11E3];
      settings.second = context[0x11E2];
      settings.option = context[0x11E7];
      slots[0] = context[0x11E8];
      slots[1] = context[0x11E9];
      slots[2] = context[0x11EA];
      slots[3] = context[0x11EB];
      slots[4] = context[0x11EC];
      slots[5] = context[0x11ED];
      slots[6] = context[0x11EE];
      settings.scene_resource = *(const u32 *)(context + 0x1200);
      settings.pending_state = *D_005AA63C;

      /* Retail leaves resource_table and conditions uninitialized on this path. */
      FUN_002bd6b0(&settings, 1);
      FUN_002bd660(0xB000, 0x80000);
      var_v1 = &advance_hyper_control_scene_setup;
      var_v1 = var_v1 == 0 ? 0 : var_v1;
      *(HyperTransitionCallback *)((u8 *)arg0 + 0x1C) = var_v1;
      return;
    }
    else
    {
      HyperRenderVector source_vector = D_00453DF0;

      set_render_source_vector((s32)&source_vector);
      D_0046FD80 = 0x3E19999A;
      if ((*D_005AA644) & 1)
      {
        FUN_0029a8f0();
        FUN_0029b000(*((s8 *) (((s8 *) SCENE_STATE) + 0x11E0)));
        thunk_FUN_0028f830();
        FUN_00291390(*((s8 *) (((s8 *) SCENE_STATE) + 0x11E0)));
      }
      if ((*D_005AA644) & 2)
      {
        temp_s0 = SCENE_STATE;

        release_character_resource_context((CharacterResourceContext *)*D_005AA608);
        *D_005AA608 = (s32)create_character_resource_context(FUN_002a8ca0((s8)temp_s0[0x11E1]), (s8)temp_s0[0x11E2], (s8)(scene_bytes = (s8 *)temp_s0)[0x11E3], 0, 1);
        *D_005AA568 = (s32)queue_file_read_by_id(D_00453C80[(s8)temp_s0[0x11E1]], 0, 1);
        FUN_002bfd90();
        FUN_002bfee0(*((s8 *) (scene_bytes + 0x11E1)), *((s8 *) (scene_bytes + 0x11E2)), 1);
        scene_state = (s8 *)SCENE_STATE;
        var_s0_2 = scene_state[0x11E3];
        if (scene_state[0x11E2] >= 3)
        {
          var_s0_2 = 4;
        }

        *D_005AA560 = (s32)queue_file_read_by_id(0xEDE, 0, 1);
        *D_005AA564 = (s32)queue_file_read_by_id(D_00453980[(s8)SCENE_STATE[0x11E1]][var_s0_2], 0, 1);
        *D_005AA558 = (s32)queue_file_read_by_id(((*((s8 *) (((s8 *) SCENE_STATE) + 0x11E6))) * 2) + 0xEE0, 0, 1);
        *D_005AA55C = (s32)queue_file_read_by_id(((*((s8 *) (((s8 *) SCENE_STATE) + 0x11E6))) * 2) + 0xEE1, 0, 1);
      }

      if ((*D_005AA644) != 0)
      {
        var_v1 = &FUN_00297c60;
        if ((&FUN_00297c60) == ((void *) 0))
        {
          var_v1 = 0;
        }
        *(HyperTransitionCallback *)((u8 *)arg0 + 0x1C) = var_v1;
        return;
      }
      else
      {
        f32 record_time;
        record_ptr = (u8 **) (((u8 *) (*(context_slot = &D_005AA60C[0]))) + 0x46C);
        *D_005AA618 = 0;
        *D_005AA610 = 0x1000B;
        record_time = (f32) (*((s32 *) ((*((u8 **) ((*record_ptr) + 0x14))) + 0xB8)));
        *D_005AA628 = 8;
        *D_005AA61C = 0;
        *D_005AA614 = record_time;
        set_audio_route_gain(0, *D_004E0610);
        request_audio_resource_on_route(0, D_00453D20[*(s32 *)(SCENE_STATE + 0x11DC)], 0);
        switch (*D_005AA630)
        {
          case 0:
            break;

          case 1:
            FUN_00143f20(1, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 0xB, 0);
          }
            FUN_0029ae60(0x9100, 0x20000, 0);
            FUN_0029aac0(0x9110, 0x20000, -1);
            break;

          case 2:
            FUN_00143f20(1, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 0xB, 0);
          }
            FUN_0029ae60(0x9100, 0x20000, 1);
            FUN_0029aac0(0x9110, 0x20000, -1);
            break;

        }

        begin_fade_decrement_with_callbacks(-1, 0, 0);
        var_v1 = &FUN_00295300;
        var_v1 = var_v1 == 0 ? 0 : var_v1;
      }
    }
      *(HyperTransitionCallback *)((u8 *)arg0 + 0x1C) = var_v1;
      return;

  }

}










