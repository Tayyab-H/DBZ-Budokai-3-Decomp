#include "m2c_prelude.h"
#include "tcb_scheduler.h"

struct tcb_record {
  char name[16];
  u32 match_mask, match_value;
  volatile u32 priority;
  void (*frame_callback)(tcb_record *);
  void (*retire_callback)(tcb_record *);
  tcb_record *previous, *next;
  u32 rest[5];
  char payload[1];
};

void FUN_00133b50(const f32 *, s32);
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_0027d330(void *, s64);
s8 FUN_0027daa0(void *);
s8 FUN_0027dab0(void *);
s16 FUN_0027dae0(void *);
void FUN_0027db20(void *);
void FUN_0027ddc0(tcb_record *);
void FUN_002c0860(void *);
typedef struct RenderRecordNode RenderRecordNode;
RenderRecordNode *acquire_render_record_node(void *, f32);
void advance_render_animation_node(RenderRecordNode *, f32);
typedef struct CollectRenderNode CollectRenderNode;
void collect_render_node_graph(CollectRenderNode *, s32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
void set_resource_translation_context(u8 *, s32);
typedef union { s64 packed; s16 ids[4]; } RenderBindingIds;
typedef struct {
  s32 node;
  u8 remaining[8];
} ArenaSelectedEntry;
typedef struct {
  u8 before_records[0x1C];
  s32 *records;
} RenderBindingTable;
typedef struct {
  u8 *header;
  RenderRecordNode *node;
} ArenaRenderLinks;
typedef struct {
  u8 *binding;
  u8 *translation;
  s32 animation_node;
  u8 unknown0C[0xA0 - 0x0C];
  tcb_record *dialog;
  u8 unknownA4[8];
  u8 target_count;
  u8 unknownAD[2];
  u8 stage;
  u8 unknownB0[2];
  u8 selected;
} RenderMenuRoot;
extern RenderBindingIds D_00470128;
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470838[2];
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s64 D_004B4B48[];
extern f32 D_004E0614[];
typedef struct {
  s32 id;
  u8 prefix[0x8C];
  s64 bits;
  u8 suffix[0xD680 - 0x98];
} ArenaActionEntry;
extern u8 D_0058F680[];
extern s8 D_005C4CB0[];
extern void FUN_002c1aa0(u8 *);
extern void FUN_002c1bc0(void *);
typedef void (*ArenaFrameUpdate)(void *);
extern void FUN_002c1cf0(void *);
typedef void (*ArenaFrameUpdateBytes)(u8 *);
extern void FUN_002c1e10(u8 *);

typedef struct {
  s32 resource;
  tcb_record *dialog;
} ArenaDialogState;
typedef struct {
  tcb_record *current;
  tcb_record *auxiliary;
} ArenaDialogHandles;

static inline void apply_arena_render_mask(u8 *work, s64 mask)
{
  tcb_record *dialog = ((ArenaDialogState *)(work + 0x9C))->dialog;
  FUN_0027d330(dialog, mask);
}

static inline void set_arena_translation(s32 address)
{
  D_00470704 = (u8 *)(u32)address;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)(u32)address, 0x2000);
  D_00470238 = 0;
}

void FUN_002c1f90(tcb_record *record)
{
  u8 *arg0 = (u8 *)record;
  s64 render_mask;
  s32 temp_a0;
  u8 *temp_a0_2;
  RenderRecordNode *new_var4;
  s32 var_a3;
  u8 *temp_s0;
  temp_s0 = (u8 *)record->rest[1];
  temp_a0 = *((s32 *) (temp_s0 + 4));
  D_00470704 = (u8 *)(u32)temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)(u32)temp_a0, 0x2000);
  D_00470238 = 0;
  temp_a0_2 = ((RenderMenuRoot *)temp_s0)->translation;
  D_00470704 = temp_a0_2;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  D_00470238 = 0;
  ;
  new_var4 = *((RenderRecordNode **) (temp_s0 + 8));
  if (new_var4 != 0)
  {
    advance_render_animation_node(new_var4, 1.0f);
    collect_render_queue_records((u8 *)new_var4);
  }
  FUN_002c0860(temp_s0);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  for (var_a3 = 0; var_a3 < 2; ++var_a3) {
    if ((D_00470838[var_a3] & 0x7FFF) == 4) {
      D_004B4B48[0] |= ((ArenaActionEntry *)D_0058F680)[var_a3].bits;
    }
  }
  render_mask = D_004B4B48[0];
  apply_arena_render_mask(temp_s0, render_mask);
  if ((D_00492FCE[0] | D_00493086[0]) & 0x1000) {
    if ((s8)FUN_0027dab0(M2C_FIELD(temp_s0, tcb_record **, 0xA0)) == 4) {
      FUN_0027db20(*((tcb_record **) (temp_s0 + 0xA0)));
      if (M2C_FIELD(temp_s0, u8 *, 0xB2) == 0)
      {
        M2C_FIELD(temp_s0, u8 *, 0xAF) = 0x0F;
        {
          s32 *slots[4] = {0};
          RenderBindingIds ids;
          s32 slot_index;

          slots[0] = (s32 *)(temp_s0 + 0x0C);
          slots[1] = (s32 *)(temp_s0 + 0x10);
          slots[2] = (s32 *)(temp_s0 + 0x2C);
          slots[3] = (s32 *)(temp_s0 + 0x14);
          ids = D_00470128;
          set_arena_translation(M2C_FIELD(temp_s0, s32 *, 4));
          {
            s32 **binding_slot;
            const s16 *resource_id;
            slot_index = 0;
            binding_slot = slots;
            resource_id = ids.ids;
            do {
              s32 old_node = **binding_slot;
              s32 new_node;
              if (old_node != 0) {
                collect_render_node_graph((CollectRenderNode *)(u32)old_node, 1);
              }
              new_node = (s32)(u32)acquire_render_record_node(
                  (void *)(u32)M2C_FIELD(M2C_FIELD(temp_s0, u8 **, 0), s32 **, 0x1C)[*resource_id], 0.0f);
              slot_index++;
              resource_id++;
              **binding_slot = new_node;
              binding_slot++;
            } while (slot_index < 4);
          }
        }
        M2C_FIELD(arg0, ArenaFrameUpdate *, 0x1C) =
            &FUN_002c1cf0 == NULL ? NULL : &FUN_002c1cf0;
      }
      else
      {
        *((s8 *) (temp_s0 + 0xAF)) = 0xD;
        M2C_FIELD(arg0, ArenaFrameUpdateBytes *, 0x1C) =
            &FUN_002c1e10 == NULL ? NULL : &FUN_002c1e10;
      }
      return;
    }
  }
  if ((s8)FUN_0027daa0(((ArenaDialogHandles *)(temp_s0 + 0xA0))->current) != 1) {
    return;
  }
  {
    s16 picked = FUN_0027dae0(M2C_FIELD(temp_s0, tcb_record **, 0xA0));
    u8 selected = M2C_FIELD(temp_s0, u8 *, 0xB2);
    u16 render_id;
    s32 context;
    s32 acquired;
    u32 selected_offset;
    RenderBindingIds ids;
    s32 slot_index;

    selected_offset = (u32)selected * sizeof(s16);
    *((s16 *)((u8 *)(selected_offset + (u32)temp_s0) + 0xB4)) = picked;
    selected = M2C_FIELD(temp_s0, u8 *, 0xB2);
    selected_offset = (u32)selected * sizeof(s16);
    D_005C4CB0[selected * 0xB80] = (s8)*((s16 *)((u8 *)(selected_offset + (u32)temp_s0) + 0xB4));
    FUN_00143f20(1, 0, *D_004E0614);
    if (!(*D_004E0614 <= 0.0f)) {
      FUN_00143d60(1, 0, 1, 0);
    }

    selected = ((RenderMenuRoot *)temp_s0)->selected;
    selected_offset = (u32)selected * sizeof(u16);
    render_id = *((u16 *)((u8 *)(selected_offset + (u32)temp_s0) + 0xB4));
    set_arena_translation(M2C_FIELD(temp_s0, s32 *, 4));
    acquired = (s32)(u32)acquire_render_record_node(
        (void *)(u32)((RenderBindingTable *)((RenderMenuRoot *)temp_s0)->binding)->records[0x56 + render_id], 25.0f);
    ((ArenaSelectedEntry *)(temp_s0 + 0x44))[selected].node = acquired;
    FUN_0027ddc0(((RenderMenuRoot *)temp_s0)->dialog);
    M2C_FIELD(temp_s0, u8 *, 0xB2)++;
    if (M2C_FIELD(temp_s0, u8 *, 0xAC) > M2C_FIELD(temp_s0, u8 *, 0xB2)) {
      M2C_FIELD(temp_s0, u8 *, 0xAF) = 0x0C;
      record->frame_callback = (void (*)(tcb_record *))
          (&FUN_002c1bc0 == NULL ? NULL : &FUN_002c1bc0);
      return;
    }

    M2C_FIELD(temp_s0, u8 *, 0xAF) = 0x0E;
    {
    s32 *slots[4] = {0};
    slots[0] = (s32 *)(temp_s0 + 0x0C);
    slots[1] = (s32 *)(temp_s0 + 0x10);
    slots[2] = (s32 *)(temp_s0 + 0x2C);
    slots[3] = (s32 *)(temp_s0 + 0x14);
    ids = D_00470128;
    set_arena_translation((s32)(u32)((ArenaRenderLinks *)(temp_s0 + 4))->header);
    {
      s32 **binding_slot;
      const s16 *resource_id;
      slot_index = 0;
      binding_slot = slots;
      resource_id = ids.ids;
      do {
        s32 old_node = **binding_slot;
        s32 new_node;
        if (old_node != 0) {
          collect_render_node_graph((CollectRenderNode *)(u32)old_node, 1);
        }
        new_node = (s32)(u32)acquire_render_record_node(
            (void *)(u32)M2C_FIELD(M2C_FIELD(temp_s0, u8 **, 0), s32 **, 0x1C)[*resource_id], 0.0f);
        slot_index++;
        resource_id++;
        **binding_slot = new_node;
        binding_slot++;
      } while (slot_index < 4);
    }
    M2C_FIELD(arg0, ArenaFrameUpdateBytes *, 0x1C) =
        &FUN_002c1aa0 == NULL ? NULL : &FUN_002c1aa0;
    }
  }
}













