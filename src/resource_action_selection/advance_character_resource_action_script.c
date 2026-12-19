#include "m2c_prelude.h"

s32 is_phase_in_window_centered_at_180(s32 phase, f32 center);
f32 measure_maximum_context_planar_distance(const void *actor);
f32 parse_resource_decimal_float(const char *text, const char **end_position);
extern s8 D_0044FB30[];
extern f32 D_0046FE30;
extern s32 D_00470570;
typedef struct ActionScriptHeader {
  s16 count;
  s16 action_count;
  u8 unused_04[2];
  s8 actor_index;
  u8 unused_07[9];
  const s16 *action_indices;
} ActionScriptHeader;

typedef struct ActionActorFilter {
  u8 unused_00[0x17D0];
  f32 frames_at_rest;
  f32 frames_in_motion;
  u8 unused_17D8[0x17E0 - 0x17D8];
  f32 alternate_frame_limit;
  u8 unused_17E4[0x1A40 - 0x17E4];
  f32 frame_selection;
  u8 unused_1A44[0x1FF9 - 0x1A44];
  s8 filter_state;
  u8 unused_1FFA[0x2010 - 0x1FFA];
  s8 has_secondary_limit;
} ActionActorFilter;

typedef struct ActionThresholds {
  s8 unused_00[8];
  s8 radius_adjustment;
  s8 phase_adjustment_a;
  s8 phase_adjustment_b;
} ActionThresholds;

typedef struct ActionScriptSlot {
  u8 unused_00[0xC];
  const ActionThresholds *thresholds;
  u8 unused_10[0x32];
  s8 active;
  u8 unused_43;
  const char *position;
  f32 delay;
  f32 value_limit;
  u8 unused_50[0x70];
} ActionScriptSlot;

extern u8 D_0058BBB0[];
#define SCRIPT_SLOT(i) ((ActionScriptSlot *)(D_0058BBB0 + (i) * 0xC0))

s32 advance_character_resource_action_script(u8 *arg0)
{
  float height_delta;

  f32 downward_adjustment;
  const ActionActorFilter *filter_actor;
  s8 *actor_view;
  s32 opposing_context_index;
  f32 opposing_ready_time;

  f32 minimum_distance;
  const char *parsed_end;
  s32 parsed_action;
  f32 parsed_value;
  f32 parsed_delay;
  f32 height_limit;
  f32 parsed_radius;

  f32 radius;

  f32 distance;
  f32 parsed_mode;
  f32 parsed_frame;

  ActionScriptSlot *slot;
  f32 secondary_frame_limit;

  f32 maximum_distance;
  f32 primary_frame_limit;
  f32 chosen_frame_limit;
  f32 phase_gate;

  s32 result;
  s32 script_slot_index;
  const ActionScriptHeader *script = (const ActionScriptHeader *)arg0;

  const char *cursor;
  s32 opposing_phase;
  s32 actor_phase;
  s32 filter_result;
  s32 scanning_filter;
  s8 *opposing_view;

  s32 gate_token;
  s32 gate_result;
  s32 scanning_gate;

  s8 filter_token;

  s8 token;

  const ActionThresholds *thresholds;
  u8 *actor;
  u8 *opposing_state;
  u8 *actor_record;

  result = script->actor_index;
  actor_record = (unsigned char *) (D_00470570 + (result * 0x2020));
  opposing_state = *((u8 **) (((s8 *) actor_record) + 0x1B84));
  actor = actor_record + 0x830;
  opposing_view = (s8 *) opposing_state;
  script_slot_index = *((s32 *) (((s8 *) actor_record) + 0x1B80));
  opposing_context_index = *((s32 *) (opposing_view + 0x1350));
  opposing_ready_time = *((f32 *) (opposing_view + 0x17C0));
  slot = SCRIPT_SLOT(script_slot_index);
  cursor = slot->position;

  thresholds = SCRIPT_SLOT(opposing_context_index)->thresholds;
  result = -3;
  if (opposing_ready_time <= 0.0f)
  {
    slot->active = -1;
    return -2;
  }
  filter_actor = (const ActionActorFilter *)actor;
  actor_view = (s8 *) actor;
  if (!((slot->delay) <= 0.0f))
  {
    return -1;
  }

  opposing_phase = is_phase_in_window_centered_at_180(*((s32 *) (opposing_view + 0x17AC)), 180.0f);
  actor_phase = is_phase_in_window_centered_at_180(*((s32 *) (actor + 0x17AC)), 180.0f);

  do
  {
    token = (s8)*cursor;
    switch (token)
    {

      case 'A':
        parsed_action = (s32)parse_resource_decimal_float(cursor + 1, &parsed_end);
        if (parsed_action < 0)
      {
        result = -1;
        slot->active = (s8)result;
      }
      else
      {
        if (!(parsed_action < script->count))
        {
          result = -1;
          slot->active = (s8)result;
        }
        else
        {
          result = script->action_indices[parsed_action];

          if (!(result < script->action_count))
          {
            result = -2;
            slot->active = -1;
          }
          else
          {
            if (result == (-1))
            {
              result = -1;
            }
            else
            {
              cursor = parsed_end;
              if ((*cursor) == 'C')
              {
                parsed_delay = parse_resource_decimal_float(cursor + 1, &parsed_end);
                slot->delay = parsed_delay;
                if (parsed_delay < 0.0f)
                {
                  slot->delay = 30.0f;
                }
                cursor = parsed_end;
              }
              else
              {
                slot->delay = 0.0f;
              }
              slot->position = cursor;
            }
          }
        }
      }
        break;

      case 'H':
        if ((*((s16 *) (opposing_view + 0xCAC))) != 0x10)
      {
        result = -1;
        slot->active = -1;
      }
      else
      {

        height_limit = parse_resource_decimal_float(cursor + 1, &parsed_end);
        if (height_limit < 0.0f)
        {
          cursor = parsed_end;
        }
        else
        {
          height_delta = *(f32 *)(opposing_view + 0x654) - *(f32 *)(actor + 0x654);

          if (opposing_phase != 0)
          {
            f32 scale = 16.0f;
            f32 adjustment = ((f32)thresholds->phase_adjustment_b) / scale;
            height_limit += adjustment;
          }
          else
          {
            f32 scale = 16.0f;
            f32 adjustment = ((f32)thresholds->phase_adjustment_a) / scale;
            height_limit += adjustment;
          }
          downward_adjustment = *((f32 *) (opposing_view + 0xD4)) * D_0046FE30;
          if (!(height_delta <= (height_limit - downward_adjustment)))
          {
            result = -1;
          }
          else
          {
            cursor = parsed_end;
          }
        }
      }
        break;

      case 'D':
        minimum_distance = 0.0f;
        parsed_radius = parse_resource_decimal_float(cursor + 1, &parsed_end);
        if (parsed_radius < 0.0f)
      {
        result = -1;
        slot->active = -1;
      }
      else
      {

        radius = parsed_radius;
        radius += (f32)thresholds->radius_adjustment;
        if ((*parsed_end) == '-')
        {
          minimum_distance = radius;
          maximum_distance = parse_resource_decimal_float(parsed_end + 1, &parsed_end);
          if (maximum_distance < 0.0f)
          {
            result = -1;
            slot->active = -1;
            break;
          }
          maximum_distance += (f32)thresholds->radius_adjustment;
        }
        else
        {
          maximum_distance = radius;
        }

        distance = measure_maximum_context_planar_distance(0);
        if (!(distance <= maximum_distance))
        {
          result = -1;
        }
        else
        {
          if (distance < minimum_distance)
          {
            result = -1;
            slot->active = -1;
          }
          else
          {
            cursor = parsed_end;
          }
        }
      }
        break;

      case 'M':
        parsed_mode = parse_resource_decimal_float(cursor + 1, &parsed_end);
        if (((s32) parsed_mode) < 0)
      {
        result = -1;
        slot->active = -1;
      }
        if (((s32) parsed_mode) != (*((s32 *) (actor + 0xBA4))))
      {
        result = -1;
        slot->active = -1;
      }
      else
      {
        cursor = parsed_end;
      }
        break;

      case 'F':
        parsed_frame = parse_resource_decimal_float(cursor + 1, &parsed_end);
        if (parsed_frame < 0.0f)
      {
        result = -1;
        slot->active = -1;
      }
      else
      {
        phase_gate = filter_actor->frame_selection;
        primary_frame_limit = (phase_gate > 0.0f)
          ? filter_actor->frames_in_motion : filter_actor->frames_at_rest;
        chosen_frame_limit = primary_frame_limit;
        if (filter_actor->has_secondary_limit != 0)
        {
          secondary_frame_limit = (phase_gate > 0.0f)
            ? filter_actor->frames_in_motion : filter_actor->alternate_frame_limit;
          chosen_frame_limit = (primary_frame_limit > secondary_frame_limit)
            ? primary_frame_limit
            : ((phase_gate > 0.0f)
              ? filter_actor->frames_in_motion : filter_actor->alternate_frame_limit);
        }
        if (!((1000.0f * parsed_frame) <= chosen_frame_limit))
        {
          result = -1;
          slot->active = -1;
        }
        else
        {
          cursor = parsed_end;
        }
      }
        break;

      case '#':
        cursor += 1;
        filter_result = -1;
        scanning_filter = 1;
        do
      {
        filter_token = (s8)*cursor;
        switch (filter_token)
        {
          case 'G':
            cursor += 1;
            if (filter_actor->filter_state != 0)
          {
            filter_result = 0;
          }
            break;

          case 'A':
            cursor += 1;
            if (filter_actor->filter_state == 0)
          {
            filter_result = 0;
          }
            break;

          case 'F':
            cursor += 1;
            if (actor_phase != 0)
          {
            filter_result = 0;
          }
            break;

          case 'B':
            cursor += 1;
            if (actor_phase == 0)
          {
            filter_result = 0;
          }
            break;

          case '_':

          case '*':
            scanning_filter = 0;
            break;

          default:
            cursor += 1;
            break;

        }

      }
      while (scanning_filter != 0);
        if (filter_result == 0)
      {
        result = -1;
        slot->active = -1;
      }
        break;

      case '*':
        cursor += 1;
        gate_result = -1;
        scanning_gate = 1;
        do
      {
        gate_token = (s8)*cursor;
        switch (gate_token)
        {
          case 'N':

          case 'S':

          case 'G':

          case 'A':

          case 'D':

          case 'W':
            if (gate_result != 1)
          {
            if (D_0044FB30[*((s16 *) (opposing_view + 0xCAC))] == gate_token)
            {
              gate_result = 1;
            }
            else
            {
              gate_result = 0;
            }
          }
            cursor += 1;
            break;

          case 'F':
            cursor += 1;
            if (opposing_phase != 0)
          {
            slot->active = -1;
            result = -1;
          }
            break;

          case 'B':
            cursor += 1;
            if (opposing_phase == 0)
          {
            slot->active = -1;
            result = -1;
          }

          /* B deliberately shares the gate terminator path. */
          case '_':

          case '#':
            scanning_gate = 0;
            break;

          default:
            cursor += 1;
            break;

        }

      }
      while (scanning_gate != 0);
        if (gate_result == 0)
      {
        result = -1;
        slot->active = -1;
      }
        break;

      case '_':
        cursor += 1;
        break;

      case '\0':
        result = -1;
        slot->active = -1;
        break;

      default:
        parsed_value = parse_resource_decimal_float(cursor, &parsed_end);
        if (((s32) parsed_value) < 0)
      {
        cursor += 1;
      }
      else
      {
        if (!(((f32) (s32)parsed_value) <= (slot->value_limit)))
        {
          result = -1;
        }
        else
        {
          cursor = parsed_end;
        }
      }
        break;

    }

  }
  while (result == (-3));
  return result;
}
