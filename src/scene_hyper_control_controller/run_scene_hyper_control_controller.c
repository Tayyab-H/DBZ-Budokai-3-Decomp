#include "m2c_prelude.h"

typedef struct { s8 slot, bank; s16 node, resource, options; } RenderRow;
typedef struct { RenderRow rows[4]; } RenderList32;
typedef struct { RenderRow rows[5]; } RenderList40;

s32 FUN_00143d60(s32 route, s32 opcode, s32 cue, s32 *result);
s32 FUN_00143f20(s32 route, s32 opcode, f32 gain);
void FUN_0028ebb0(void *task, s32 flags, void *bank, s32 key);
void FUN_0028ec10(void *task, void *bank, s32 key, s32 flags);
void FUN_0028ee90(void *tasks, void *banks, void *map, void *nodes, void *params, s32 mode, s32 stack, s32 flags);
void FUN_00291bf0(void);
void FUN_002a8f00(void);
void FUN_002a94b0(s32 flags);
void FUN_002b4e40(s32 mode, s32 *roster, s32 reserved, s32 flags);
void FUN_002b5030(s32 mode, s32 player, s32 selection);
void FUN_002b5330(s32 mode, const s8 *unlock_flags, s32 arg2, s32 heap, s32 arg4);
void FUN_002b5fd0(u64 events, u8 ports);
void FUN_002bd6b0(void *options, s32 mode);
void FUN_002bfc00(void *mode);
void FUN_002bfc50(void);
void begin_fade_increment_with_callbacks(s32 speed, s32 after, s32 flags);
typedef struct CollectRenderNode CollectRenderNode;
void collect_render_node_graph(CollectRenderNode *node, s32 release);
struct TaskRecord;
void retire_tcb_record(struct TaskRecord *record);
extern void FUN_002935f0(u8 *task);
extern const RenderList32 D_00453E30;
extern const RenderList40 D_00453E50;
/* Native pad storage is eight 0xB8-byte records rooted at D_00492FC0. */
typedef struct {
  u8 prefix[0xC];
  u16 held, menu_flags, previous, navigation;
  u8 intermediate[0x58];
  u16 secondary_held, secondary_flags, secondary_previous, repeat_navigation;
  u8 tail[0x44];
} SceneControllerPad;
extern SceneControllerPad D_00492FC0[8];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern s8 D_00511450[];
extern s8 D_00511479[];
typedef struct TaskRecord TaskRecord;
/* The hyper-control state at 005AA5B0, after the task table at 005AA5A0. Its per-mode task slots
   are handed out by address, so calls may change any field: retail reloads them after calls. */
typedef struct HyperControlState {
    u8 *mode_tasks[3];                  /* 0x00: one per mode */
    TaskRecord *tcb;                    /* 0x0C */
    u8 pad10[0xC];
    u8 *banks[3];                       /* 0x1C */
    M2C_UNK map[3];                     /* 0x28 */
    M2C_UNK nodes[4];                   /* 0x34 */
    CollectRenderNode *render_graph;    /* 0x44 */
    u8 pad48[0xC];
    u8 *scene;                          /* 0x54 */
    u8 pad58[0x18];
    s32 field_70;                       /* 0x70 */
    u8 pad74[0x10];
    s32 mode;                           /* 0x84 */
    u8 *transition_source;              /* 0x88 */
    s32 field_8C;                       /* 0x8C */
    s32 field_90;                       /* 0x90 */
    s32 field_94;                       /* 0x94 */
    u8 pad98[0x1C];
    s32 field_B4;                       /* 0xB4 */
    u8 padB8[0x4];
    s32 field_BC;                       /* 0xBC */
} HyperControlState;
extern u8 *D_005AA5A0[4];               /* task table, filled by FUN_0028ee90 */
extern HyperControlState D_005AA5B0;
extern void FUN_00291970(void);
extern void advance_hyper_control_mode_two_transition(u8 *);
extern void advance_hyper_control_scene_transition(u8 *);
extern void advance_hyper_control_task_when_ready(u8 *);
extern void finish_hyper_control_selection_load(u8 *);

void run_scene_hyper_control_controller(u8 *current_task)
{
  struct {
    s8 lead[5];
    s8 cells[7];
    s32 profile;
    s32 extra;
    void *optional;
    s32 selections[7];
  } options;
  s32 roster[8];
  struct { s32 prefix[4]; s32 selector; s32 reserved; s32 tail[6]; } fade_state;
  RenderList40 quit_render, mode2_render;
  RenderList32 mode_render;
  u8 *scene;
  s8 *cells;
  u8 *transition_source;
  s32 roster_index;
  s16 *selection_in;
  s32 *roster_out;
  u8 **next_task_slot;
  u8 **prior_task_slot;
  u16 *current_nav, *repeat_nav;
  s32 direction;
  s32 pad_offset;
  s32 saved_scene_word;
  s32 prior_mode;
  s32 next_mode;
  u16 buttons;
  s32 port;
  FUN_00291bf0();
  port = *D_004B4B63;
  pad_offset = port * 0xB8;
  buttons = D_00492FC0[port].menu_flags;
  if (buttons & 1)
  {
    u64 route_event = (0xC0040ULL << 32) | 0x40000;
    u32 enabled_ports = (1u << (u32)port) & 0xFFu;
    FUN_002b5fd0(route_event, enabled_ports);
    return;
  }
  if (buttons & 0x1008)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    quit_render = D_00453E50;
    FUN_0028ee90(D_005AA5A0, D_005AA5B0.banks, D_005AA5B0.map, D_005AA5B0.nodes, &quit_render, 0x9200, 0x20000, 0x300000);
    FUN_0028ec10(D_005AA5B0.mode_tasks[1], D_005AA5B0.banks[0], 0x25, 0);
    FUN_0028ebb0(D_005AA5B0.mode_tasks[1], 0, D_005AA5B0.banks[0], 0x25);
    FUN_0028ec10(D_005AA5B0.mode_tasks[2], D_005AA5B0.banks[0], 0x26, 0);
    FUN_0028ebb0(D_005AA5B0.mode_tasks[2], 0, D_005AA5B0.banks[0], 0x26);
    if (D_005AA5B0.render_graph != 0)
    {
      collect_render_node_graph(D_005AA5B0.render_graph, 1);
      D_005AA5B0.render_graph = 0;
    }
    if (D_005AA5B0.tcb != 0)
    {
      retire_tcb_record(D_005AA5B0.tcb);
      D_005AA5B0.tcb = 0;
    }
    {
      void (*callback)(u8 *) = advance_hyper_control_task_when_ready;
      *(void (**)(u8 *))(current_task + 0x1C) = callback == 0 ? 0 : callback;
    }
    return;
  }
  if (buttons & 0x4000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    switch (D_005AA5B0.mode)
    {
      case 0:
        roster_index = 0;
        roster[0] = 0;
        roster_out = roster;
        selection_in = (s16 *)(D_005AA5B0.scene + 0x11F0);
        do
      {
        if ((*selection_in) != (-1))
        {
          roster[0] += 1;
        }
        roster_out[1] = *selection_in;
        selection_in += 1;
        roster_out += 1;
      }
      while (++roster_index < 7);
        FUN_002b5330(0xB000, D_00511479, 0, 0x303000, 0);
        FUN_002b5030(0, *D_004B4B63, *D_00511450);
        FUN_002b4e40(0, roster, 0, 0);
        {
          void (*callback)(u8 *) = finish_hyper_control_selection_load;
          *(void (**)(u8 *))(current_task + 0x1C) = callback == 0 ? 0 : callback;
        }
        return;

      case 1:
        scene = D_005AA5B0.scene;
        cells = options.cells;
        options.lead[0] = *D_00511450;
        options.lead[1] = *(s8 *)(scene + 0x11E1);
        options.lead[2] = *(s8 *)(scene + 0x11E3);
        options.lead[3] = *(s8 *)(scene + 0x11E2);
        options.lead[4] = *(s8 *)(scene + 0x11E7);
        cells[0] = *(s8 *)(scene + 0x11E8);
        cells[1] = *(s8 *)(scene + 0x11E9);
        cells[2] = *(s8 *)(scene + 0x11EA);
        cells[3] = *(s8 *)(scene + 0x11EB);
        cells[4] = *(s8 *)(scene + 0x11EC);
        cells[5] = *(s8 *)(scene + 0x11ED);
        cells[6] = *(s8 *)(scene + 0x11EE);
        options.profile = *(s32 *)(scene + 0x1200);
        options.extra = 0;
        options.optional = 0;
        options.selections[0] = *(s16 *)(scene + 0x11F0);
        options.selections[1] = *(s16 *)(scene + 0x11F2);
        options.selections[2] = *(s16 *)(scene + 0x11F4);
        options.selections[3] = *(s16 *)(scene + 0x11F6);
        options.selections[4] = *(s16 *)(scene + 0x11F8);
        options.selections[5] = *(s16 *)(scene + 0x11FA);
        options.selections[6] = *(s16 *)(scene + 0x11FC);
        FUN_002bd6b0(&options, 1);
        fade_state.selector = 2;
        fade_state.reserved = 0;
        FUN_002bfc00(&fade_state);
        begin_fade_increment_with_callbacks(0xA, (s32)FUN_00291970, 0);
        {
          void (*callback)(u8 *) = FUN_002935f0;
          *(void (**)(u8 *))(current_task + 0x1C) = callback == 0 ? 0 : callback;
        }
        return;

      case 2:
        D_005AA5B0.transition_source = (void *) 0;
        mode2_render = D_00453E50;
        mode2_render.rows[2].resource = 0x20;
        FUN_0028ee90(D_005AA5A0, D_005AA5B0.banks, D_005AA5B0.map, D_005AA5B0.nodes, &mode2_render, 0x9200, 0x20000, 0x300000);
        FUN_0028ec10(D_005AA5B0.mode_tasks[1], D_005AA5B0.banks[0], 0x25, 0);
        FUN_0028ebb0(D_005AA5B0.mode_tasks[1], 0, D_005AA5B0.banks[0], 0x25);
        FUN_0028ec10(D_005AA5B0.mode_tasks[2], D_005AA5B0.banks[0], 0x26, 0);
        FUN_0028ebb0(D_005AA5B0.mode_tasks[2], 0, D_005AA5B0.banks[0], 0x26);
        if (D_005AA5B0.render_graph != 0)
      {
        collect_render_node_graph(D_005AA5B0.render_graph, 1);
        D_005AA5B0.render_graph = 0;
      }
        if (D_005AA5B0.tcb != 0)
      {
        retire_tcb_record(D_005AA5B0.tcb);
        D_005AA5B0.tcb = 0;
      }
        FUN_002a94b0(0x40000000);
        D_005AA5B0.field_70 = 0;
        D_005AA5B0.field_BC = 0;
        D_005AA5B0.field_90 = 0;
        D_005AA5B0.field_8C = 0;
        saved_scene_word = D_005AA5B0.field_B4;
        D_005AA5B0.field_B4 = 0;
        *((s32 *) (((s8 *) D_005AA5B0.scene) + 0x11D4)) = -1;
        *((s32 *) (((s8 *) D_005AA5B0.scene) + 0x11D8)) = -1;
        D_005AA5B0.field_94 = 0;
        transition_source = D_005AA5B0.transition_source;
        if (transition_source != 0)
      {
        *(f32 *)(D_005AA5B0.scene + 0x11C0) = *(f32 *)(transition_source + 0x10);
        *(f32 *)(D_005AA5B0.scene + 0x11C8) = *(f32 *)(D_005AA5B0.transition_source + 0x18);
      }
        FUN_002bfc50();
        FUN_002a8f00();
        {
          u8 *task = D_005AA5A0[0];
          void (*callback)(u8 *) = advance_hyper_control_scene_transition;
          *(void (**)(u8 *))(task + 0x1C) = callback == 0 ? 0 : callback;
        }
        {
          void (*callback)(u8 *) = advance_hyper_control_mode_two_transition;
          D_005AA5B0.field_B4 = saved_scene_word;
          *(void (**)(u8 *))(current_task + 0x1C) = callback == 0 ? 0 : callback;
        }
        return;

    }

    return;
  }
  else
  {
    current_nav = (u16 *)((u8 *)D_00492FD2 + pad_offset);
    repeat_nav = (u16 *)((u8 *)D_00493032 + pad_offset);
    direction = (*current_nav | *repeat_nav) & 0x50;
    prior_mode = D_005AA5B0.mode;
    switch (direction)
    {
      case 0x10:
        next_mode = (s32)((u32)prior_mode + 2u) % 3;
        break;
      case 0x40:
        next_mode = (s32)((u32)prior_mode + 1u) % 3;
        break;
      default:
        return;
    }
    FUN_00143f20(0, 0, *D_004E0614);

        if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 2, 0);
      }
        mode_render = D_00453E30;
        mode_render.rows[0].slot = (s8)(prior_mode + 4);
        mode_render.rows[0].node = (s16)(prior_mode + 1);
        mode_render.rows[1].slot = (s8)(next_mode + 4);
        mode_render.rows[1].node = (s16)(next_mode + 1);
        FUN_0028ee90(D_005AA5A0, D_005AA5B0.banks, D_005AA5B0.map, D_005AA5B0.nodes, &mode_render, 0x9200, 0x20000, 0x300000);
        if (prior_mode != 0)
      {
        prior_task_slot = &D_005AA5B0.mode_tasks[prior_mode];
        FUN_0028ec10(*prior_task_slot, D_005AA5B0.banks[0], prior_mode + 0x24, 0);
        FUN_0028ebb0(*prior_task_slot, 0, D_005AA5B0.banks[0], prior_mode + 0x24);
      }
        if (next_mode != 0)
      {
        next_task_slot = &D_005AA5B0.mode_tasks[next_mode];
        FUN_0028ec10(*next_task_slot, D_005AA5B0.banks[0], next_mode + 0x24, 0);
        FUN_0028ebb0(*next_task_slot, 0, D_005AA5B0.banks[0], next_mode + 0x24);
        FUN_0028ebb0(D_005AA5B0.tcb, 0, D_005AA5B0.banks[0], next_mode + 0x24);
      }

    D_005AA5B0.mode = next_mode;

  }
}

















