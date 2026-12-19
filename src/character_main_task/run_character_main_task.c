#include "m2c_prelude.h"
#include <stddef.h>

M2C_UNK FUN_001aaa60();
M2C_UNK FUN_001ab000();
M2C_UNK FUN_001abd30();
s32 FUN_001c09a0();
M2C_UNK FUN_001c3e10();
M2C_UNK FUN_001d8fe0();
M2C_UNK FUN_001de4b0();
M2C_UNK FUN_001df170();
s32 FUN_001ea230(void);
M2C_UNK FUN_001ea300();
M2C_UNK advance_character_animation_status_record();
void advance_character_animation_track_request(void *);
M2C_UNK build_character_shot_control_candidates();
M2C_UNK cancel_character_animation_transition();
M2C_UNK copy_character_motion_adjustment_node_vectors();
void copy_motion_alternate_to_primary(void *);
void dispatch_character_action_callback(s32, void *);
M2C_UNK find_character_motion_event_proximity();
f32 find_collision_surface_height_at_xz(f32 x, f32 z);
M2C_UNK initialize_character_animation_record_pair();
M2C_UNK process_character_motion_event_actions();
s32 process_character_motion_pair_response(void *);
M2C_UNK refresh_character_animation_binding_if_ready();
M2C_UNK release_character_animation_rpc_state_if_active();
M2C_UNK reset_character_animation_request_state();
s32 resolve_character_motion_node_overlap();
s32 select_character_pair_motion_response(void *);
M2C_UNK snapshot_character_animation_cached_state();
M2C_UNK snapshot_character_animation_phase_values();
void stop_character_timed_flag_state(void *);
M2C_UNK thunk_FUN_00233e50();
s32 update_character_animation_pair_bias(void);
M2C_UNK update_character_motion_adjustment_nodes();
M2C_UNK update_character_timed_flag_state();
M2C_UNK update_character_view_projection_coordinates();
extern u8 *D_00470570;
extern u8 D_004E0660[];

typedef struct { u8 *character; u8 *linked; } CharacterActionArguments;

typedef struct SceneCallbackNode SceneCallbackNode;
struct SceneCallbackNode {
  f32 x, y, z;
  u8 unknown0c[0x14];
  f32 margin_scale;
  u8 unknown24[4];
  s32 (*callback)(void *, s32, s32);
  void *callback_argument;
  u8 unknown30[8];
  u32 flags;
  SceneCallbackNode *next;
};
typedef char SceneCallbackNodeSize[(sizeof(SceneCallbackNode) == 0x40) ? 1 : -1];
typedef char SceneCallbackNodeCallback[(offsetof(SceneCallbackNode, callback) == 0x28) ? 1 : -1];
typedef char SceneCallbackNodeFlags[(offsetof(SceneCallbackNode, flags) == 0x38) ? 1 : -1];

#define ACTIVE_CHARACTER_COUNT(base) (*(s32 *) ((base) + 0x88D8))

static inline void main_task_respond_if_allowed(s8 *render, u8 *record)
{
  s32 mode = *((s32 *) (render + 0x88F8));
  if ((mode == 4 || mode == 5) &&
      (*((s8 *) (render + 0x8AB2)) == 0 ||
       *((s8 *) (render + 0x8AB3)) != *((s32 *) (*((u8 **) (record + 0x1354)) + 0x1350))))
    process_character_motion_pair_response(record);
}

/* Each response samples the current render context with its own slot. */
static inline void main_task_respond_to_slot(s32 slot_offset)
{
  s8 *render = (s8 *) D_00470570;
  u8 *record = *((u8 **) (render + slot_offset));
  main_task_respond_if_allowed(render, record);
}

static inline void main_task_update_rotation_bias(u8 *first, s32 count, s8 *render)
{
  u8 *cursor;
  s32 index;
  const s32 limit = count;
  index = 0;
  if (index < limit)
  {
    cursor = first;
    do
    {
      s16 action = *((s16 *) (cursor + 0xCAC));
      if (action == 0x1B || action == 0x1D)
      {
        *((s8 *) (render + 0x8976)) = (s8) update_character_animation_pair_bias();
        break;
      }
      if (action == 9 && *((s16 *) (*((u8 **) (cursor + 0x1354)) + 0xCAC)) == 0xB)
      {
        *((s8 *) (render + 0x8976)) = (s8) index;
        break;
      }
      index += 1;
      cursor += 0x2020;
    } while (index < limit);
  }
}

static inline void main_task_update_rotation_bias_from_context(u8 *first, s8 *render)
{
  s32 count = ACTIVE_CHARACTER_COUNT(render);
  main_task_update_rotation_bias(first, count, render);
}

static inline s32 main_task_snapshot_animation_records(u8 *render, u8 *first)
{
  s32 count;
  s32 index = 0;
  u8 *cursor;
  count = ACTIVE_CHARACTER_COUNT(render);
  if (index < count)
  {
    cursor = first;
    do
    {
      snapshot_character_animation_cached_state(cursor);
      snapshot_character_animation_phase_values(cursor);
      update_character_motion_adjustment_nodes(cursor);
      advance_character_animation_track_request(cursor + 0x650);
      advance_character_animation_track_request(cursor + 0xCD0);
      index += 1;
      count = ACTIVE_CHARACTER_COUNT(render);
      cursor += 0x2020;
    } while (index < count);
  }
  return count;
}

struct tcb_record;
void run_character_main_task(struct tcb_record *unused_record)
{
  u8 *sp60;
  volatile int sp64;
  u8 *sp68;
  volatile int sp6C;
  CharacterActionArguments primary_action;
  CharacterActionArguments secondary_action;
  f32 temp_f2;
  s16 temp_a1;
  u8 temp_v0;
  int new_var4;
  s16 temp_v1_2;
  s16 temp_v1_4;
  unsigned short new_var6;
  s32 (*temp_v0_4)(void *, s32, s32);
  s32 temp_v1;
  s32 temp_v1_3;
  s32 temp_v1_5;
  s32 temp_v1_6;
  s32 var_a2;
  s32 var_a3;
  s32 var_s2_5;
  s32 var_s2_8;
  s32 var_s3;
  s32 bias_index;
  u8 *bias_cursor;
  s32 snapshot_count;
  s32 character_count;
  s32 var_s3_5;
  u8 *var_s2;
  s32 var_s3_6;
  s32 var_s4;
  s32 var_t1;
  s8 *new_var5;
  u8 var_v0_2;
  u8 *temp_a0;
  u8 *temp_a0_2;
  u8 *temp_s1;
  u8 *temp_s2;
  u8 *temp_s2_2;
  u8 *temp_s4;
  u8 *temp_v0_3;
  s32 var_s3_2;
  u16 var_s3_3;
  f32 temp_f1;
  u8 *var_a0;
  u8 *var_a2_2;
  u8 *var_s0;
  u8 *var_s2_2;
  SceneCallbackNode *var_s2_3;
  u8 *var_s2_4;
  u8 *var_s2_6;
  u8 *var_s2_7;
  u8 *var_s3_4;
  u8 *var_t0;
  u8 *var_v0;
  u8 *new_var2;
  volatile short new_var;
  var_s3_2 = 0;
  temp_s1 = D_00470570;
  snapshot_count = ACTIVE_CHARACTER_COUNT(temp_s1);
  var_s0 = (u8 *) temp_s1 + 0x830;
  if (var_s3_2 < snapshot_count)
  {
    var_s2_2 = var_s0;
    do
    {
      snapshot_character_animation_cached_state(var_s2_2);
      snapshot_character_animation_phase_values(var_s2_2);
      update_character_motion_adjustment_nodes(var_s2_2);
      advance_character_animation_track_request(var_s2_2 + 0x650);
      advance_character_animation_track_request(var_s2_2 + 0xCD0);
      var_s3_2 += 1;
      snapshot_count = ACTIVE_CHARACTER_COUNT(temp_s1);
      var_s2_2 += 0x2020;
    } while (var_s3_2 < snapshot_count);
  }
  if (*((s32 *) (temp_s1 + 0x88EC)) != 0)
    return;
  {
    {
      const s32 limit = snapshot_count;
      bias_index = 0;
      if (bias_index < limit)
      {
        bias_cursor = var_s0;
        do
        {
          s16 action = *((s16 *) (bias_cursor + 0xCAC));
          if (action == 0x1B || action == 0x1D)
          {
            *((s8 *) (temp_s1 + 0x8976)) = (s8) update_character_animation_pair_bias();
            break;
          }
          if (action == 9 && *((s16 *) (*((u8 **) (bias_cursor + 0x1354)) + 0xCAC)) == 0xB)
          {
            *((s8 *) (temp_s1 + 0x8976)) = (s8) bias_index;
            break;
          }
          bias_index += 1;
          bias_cursor += 0x2020;
        } while (bias_index < limit);
      }
    }
    ;
    var_s3_2 = 0;
    if (var_s3_2 < ACTIVE_CHARACTER_COUNT(temp_s1))
    {
      var_s2_2 = (u8 *) temp_s1;
      do
      {
        s32 rotated_index = (*((s8 *) (temp_s1 + 0x8976)) + var_s3_2) % ACTIVE_CHARACTER_COUNT(D_00470570);
        *((u8 **) (var_s2_2 + 0x88DC)) = (u8 *) temp_s1 + rotated_index * 0x2020 + 0x830;
        copy_motion_alternate_to_primary(*((void **) (*((u8 **) (var_s2_2 + 0x88DC)) + 0xB88)));
        var_s3_2 += 1;
        *((f32 *) (*((u8 **) (var_s2_2 + 0x88DC)) + 0x18A0)) = 1.0f;
        var_s2_2 += 4;
      } while (var_s3_2 < ACTIVE_CHARACTER_COUNT(temp_s1));
    }
    new_var2 = *((u8 **) (((s8 *) D_00470570) + 0x88DC));
    initialize_character_animation_record_pair(new_var2);
    initialize_character_animation_record_pair(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
    sp60 = *((u8 **) (((s8 *) D_00470570) + 0x88DC));
    *((f32 *) (((s8 *) sp60) + 0x17CC)) = (f32) (*((f32 *) (((s8 *) sp60) + 0x17C0)));
    temp_v0_3 = *((u8 **) (D_00470570 + 0x88E0));
    *((f32 *) (temp_v0_3 + 0x17CC)) = *((f32 *) (temp_v0_3 + 0x17C0));
    var_s2_3 = (SceneCallbackNode *) (u32) FUN_001ea230();
    if (*((s8 *) (D_00470570 + 0x8AB9)) != 0)
      goto scene_callback_list_done;
    while (var_s2_3 != 0)
    {
        if ((var_s2_3->flags & 0xA) == 0)
        {
          f32 surface = find_collision_surface_height_at_xz(var_s2_3->x, var_s2_3->z);
          f32 margin = var_s2_3->margin_scale * 0.25f;
          f32 threshold = var_s2_3->y;
          surface += margin;
          if (!(surface <= threshold))
          {
            temp_v0_4 = var_s2_3->callback;
            if (temp_v0_4 != 0 && temp_v0_4(var_s2_3->callback_argument, 4, 0) != 0)
              var_s2_3->flags |= 2;
          }
        }
      var_s2_3 = var_s2_3->next;
    }
scene_callback_list_done:
    FUN_001c3e10();
    if ((*((s16 *) (((s8 *) temp_s1) + 0x8944))) == 0)
    {
      var_s4 = 0;
      var_s3_2 = 0;
      if (var_s3_2 < ACTIVE_CHARACTER_COUNT(temp_s1))
      {
        var_s2_2 = (u8 *) temp_s1;
        do
        {
          s32 keep_scanning = !select_character_pair_motion_response(*((void **) (var_s2_2 + 0x88DC)));
          if (keep_scanning)
            goto next_ordered_character;
          var_s4 = 1;
          break;
next_ordered_character:
          var_s3_2 += 1;
          var_s2_2 += 4;
        } while (var_s3_2 < ACTIVE_CHARACTER_COUNT(temp_s1));
      }
      if (var_s4 == 0)
      {
        new_var5 = (s8 *) D_00470570;
        temp_s2 = *((u8 **) (new_var5 + 0x88DC));
        *((u8 *) (temp_s2 + 0x2007)) = 0;
        temp_v1 = *((s32 *) (new_var5 + 0x88F8));
        if (temp_v1 != 4)
        {
          if (temp_v1 == 5)
          {
            goto block_40;
          }
        }
        else
        {
          block_40:
          temp_v1_2 = *((s16 *) (((s8 *) temp_s2) + 0xCAC));

          if (((temp_v1_2 != 0x1B) && (temp_v1_2 != 0x1D)) && (resolve_character_motion_node_overlap(temp_s2) != 0))
          {
            primary_action.character = temp_s2;
            primary_action.linked = *((u8 **) (temp_s2 + 0x1354));
            dispatch_character_action_callback(0, &primary_action);
          }
        }
        new_var5 = (s8 *) D_00470570;
        temp_s2_2 = *((u8 **) (new_var5 + 0x88E0));
        *((u8 *) (temp_s2_2 + 0x2007)) = 0;
        temp_v1_3 = *((s32 *) (new_var5 + 0x88F8));
        if (temp_v1_3 != 4)
        {
          if (temp_v1_3 == 5)
          {
            goto block_47;
          }
        }
        else
        {
          block_47:
          temp_v1_4 = *((s16 *) (((s8 *) temp_s2_2) + 0xCAC));

          if (((temp_v1_4 != 0x1B) && (temp_v1_4 != 0x1D)) && (resolve_character_motion_node_overlap(temp_s2_2) != 0))
          {
            secondary_action.character = temp_s2_2;
            secondary_action.linked = *((u8 **) (temp_s2_2 + 0x1354));
            dispatch_character_action_callback(0, &secondary_action);
          }
        }
        main_task_respond_to_slot(0x88DC);
        main_task_respond_to_slot(0x88E0);
        process_character_motion_event_actions(*((u8 **) (((s8 *) D_00470570) + 0x88DC)));
        process_character_motion_event_actions(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
        find_character_motion_event_proximity(*((u8 **) (((s8 *) D_00470570) + 0x88DC)));
        find_character_motion_event_proximity(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
      }
    }
    build_character_shot_control_candidates(*((u8 **) (((s8 *) D_00470570) + 0x88DC)));
    build_character_shot_control_candidates(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
    FUN_001ea300();
    FUN_001de4b0(*((u8 **) (((s8 *) D_00470570) + 0x88DC)));
    FUN_001de4b0(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
    update_character_view_projection_coordinates(*((u8 **) (((s8 *) D_00470570) + 0x88DC)));
    update_character_view_projection_coordinates(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
    var_a2 = 0;
    character_count = ACTIVE_CHARACTER_COUNT(temp_s1);
    if (var_a2 < character_count)
    {
      var_a0 = var_s0;
      do
      {
        var_a2 += 1;
        *((f32 *) (((s8 *) var_a0) + 0x1398)) = (f32) (*((f32 *) (((s8 *) (*((u8 **) (((s8 *) var_a0) + 0x1354)))) + 0x1390)));
        *((f32 *) (((s8 *) var_a0) + 0x139C)) = (f32) (*((f32 *) (((s8 *) (*((u8 **) (((s8 *) var_a0) + 0x1354)))) + 0x1394)));
        *((s32 *) (((s8 *) var_a0) + 0x13A0)) = 0xBF800000;
        character_count = ACTIVE_CHARACTER_COUNT(temp_s1);
        var_a0 += 0x2020;
      }
      while (var_a2 < character_count);
    }
    var_a3 = 0;
    if (var_a3 < character_count)
    {
      var_a2_2 = var_s0;
      do
      {
        temp_a1 = *((s16 *) (((s8 *) var_a2_2) + 0x1FF0));
        if (temp_a1 == 0)
        {
          var_v0 = (void *) 0;
        }
        else
        {
          var_v0 = (&(*D_004E0660)) + (temp_a1 * 0x28);
        }
        if (var_v0 != ((void *) 0))
        {
          var_v0_2 = *((u8 *) (((s8 *) var_v0) + 0x15));
        }
        else
        {
          var_v0_2 = 0;
        }
        if ((var_v0_2 & 0xFF) == 0x6A)
        {
          temp_f2 = *((f32 *) (((s8 *) var_a2_2) + 0x1390));
          temp_f1 = *((f32 *) (((s8 *) var_a2_2) + 0x1394));
          *((f32 *) (((s8 *) var_a2_2) + 0x1390)) = (f32) (*((f32 *) (((s8 *) var_a2_2) + 0x1398)));
          *((f32 *) (((s8 *) var_a2_2) + 0x1394)) = (f32) (*((f32 *) (((s8 *) var_a2_2) + 0x139C)));
          *((f32 *) (((s8 *) var_a2_2) + 0x1398)) = temp_f2;
          *((f32 *) (((s8 *) var_a2_2) + 0x139C)) = temp_f1;
          *((f32 *) (((s8 *) var_a2_2) + 0x13A0)) = (f32) (-(*((f32 *) (((s8 *) var_a2_2) + 0x13A0))));
        }
        var_a3 += 1;
        character_count = ACTIVE_CHARACTER_COUNT(temp_s1);
        var_a2_2 += 0x2020;
      }
      while (var_a3 < character_count);
    }
    var_s2_5 = 0;
    if (var_s2_5 < character_count)
    {
      var_s3_4 = temp_s1;
      do
      {
        temp_s4 = *((u8 **) (((s8 *) var_s3_4) + 0x88DC));
        if (FUN_001c09a0(temp_s4) != 0)
        {
          reset_character_animation_request_state(temp_s4);
          cancel_character_animation_transition(temp_s4);
          stop_character_timed_flag_state(*((void **) (temp_s4 + 0x1354)));
          release_character_animation_rpc_state_if_active(temp_s4);
          FUN_001d8fe0(temp_s4, 0);
        }
        var_s2_5 += 1;
        var_s3_4 += 4;
      }
      while (var_s2_5 < ACTIVE_CHARACTER_COUNT(temp_s1));
    }
    FUN_001df170(*((u8 **) (((s8 *) D_00470570) + 0x88DC)));
    FUN_001df170(*((u8 **) (((s8 *) D_00470570) + 0x88E0)));
    var_s3_5 = 0;
    character_count = ACTIVE_CHARACTER_COUNT(temp_s1);
    if (var_s3_5 < character_count)
    {
      var_s2 = var_s0;
      do
      {
        *((s32 *) (var_s2 + 0x17F0)) = 0;
        *((s16 *) (var_s2 + 0x17F8)) = 0;
        *((s32 *) (var_s2 + 0x1864)) = 0;
        *((s32 *) (var_s2 + 0x17BC)) = 0;
        copy_character_motion_adjustment_node_vectors(var_s2);
        refresh_character_animation_binding_if_ready(var_s2);
        thunk_FUN_00233e50(var_s2);
        var_s3_5 += 1;
        character_count = ACTIVE_CHARACTER_COUNT(temp_s1);
        var_s2 += 0x2020;
      }
      while (var_s3_5 < character_count);
    }
    var_s3_6 = 0;
    if (var_s3_6 < character_count)
    {
      var_s2_7 = var_s0;
      do
      {
        update_character_timed_flag_state(var_s2_7);
        if ((*((s16 *) (((s8 *) var_s2_7) + 0x13A4))) <= (0 - 1))
        {
          FUN_001aaa60(var_s2_7 + 0x1360);
        }
        else
        {
          FUN_001ab000(var_s2_7 + 0x1360);
        }
        var_s3_6 += 1;
        character_count = ACTIVE_CHARACTER_COUNT(temp_s1);
        var_s2_7 += 0x2020;
      }
      while (var_s3_6 < character_count);
    }
    var_s2_8 = 0;
    if (var_s2_8 < character_count)
    {
      do
      {
        if ((*((s8 *) (((s8 *) var_s0) + 0x1FF8))) >= 2)
        {
          advance_character_animation_status_record(var_s0);
        }
        else
        {
          FUN_001abd30(var_s0 + 0x1360);
        }
        var_s2_8 += 1;
        var_s0 += 0x2020;
      }
      while (var_s2_8 < (ACTIVE_CHARACTER_COUNT(temp_s1)));
    }
  }
}
