#include "m2c_prelude.h"

typedef struct {
  u8 prefix[0x20];
  s16 fighter;
  s16 costume;
  u8 state[6];
  s16 order;
  u8 mode_data[8];
  s32 points;
  s32 initial_points;
  u8 rule_data[8];
  s16 skill_count;
  s16 inline_skills[5];
} SceneSlot;

typedef struct {
  SceneSlot slots[4];
  u8 configuration[0x12];
  s16 mode;
  s16 subtype;
  s16 initial_slot;
  u8 settings[4];
  s32 result;
  u8 tail[0x20];
} SceneFields;

typedef union {
  SceneFields fields;
  s128 chunks[24];
} ScenePacket;

typedef char SceneSizeMustBe180[sizeof(ScenePacket) == 0x180 ? 1 : -1];
typedef char SceneSlotMustBe50[sizeof(SceneSlot) == 0x50 ? 1 : -1];

typedef struct {
  u8 state[0x50];
  s16 skill_count;
  s16 skills[7];
} ScenePreset;

typedef struct {
  s16 skill_count;
  s16 skills[7];
} SceneLoadout;

typedef struct {
  u8 prefix[0x5C10];
  s8 point_units[2];
  SceneLoadout loadout[2];
} SceneMenu;

extern const ScenePacket D_004310D0;
extern const ScenePacket D_0042FDC0[];
extern const ScenePreset D_00447440[];
extern SceneMenu D_005C4140;
extern s8 D_004B4B40[];
extern s8 D_004B4B41[];
extern s8 D_004B4B59[];
extern s8 D_004B4B5A[];
extern s8 D_004B4B5B[];
extern s8 D_004B4B63[];
extern s16 D_004E05E0[];

extern void *memcpy_00125740(void *destination, const void *source, u32 byte_count);
extern void FUN_001b10d0(void *packet, s32 scenario);

static inline void *scene_skill_buffer(ScenePacket *packet, s32 slot)
{
  /* Both rows share the scene backing; the seven-halfword copy extends beyond a logical row. */
  return (u8 *)packet + slot * 0x50 + 0x46;
}

void FUN_001b13f0(s32 scenario)
{
  ScenePacket packet = D_004310D0;

  switch (*D_004B4B41) {
    case 0: {
      s32 i = 0;
      const s8 *menu = D_004B4B40;
      u8 *row = (u8 *)&packet;
      do {
        SceneSlot *slot = (SceneSlot *)row;
        const ScenePreset *preset;
        slot->fighter = menu[0x1C];
        slot->costume = menu[0x1E];
        preset = &D_00447440[slot->fighter];
        slot->skill_count = preset->skill_count;
        memcpy_00125740(row + 0x46, preset->skills, (u32)((s32)preset->skill_count * 2));
        slot->order = -1;
        ++i;
        ++menu;
        row += 0x50;
      } while (i < 2);
      packet.fields.mode = 6;
      packet.fields.initial_slot = -1;
      packet.fields.result = -2;
      packet.fields.subtype = *D_004B4B5B;
      break;
    }

    case 3: {
      s32 i = 0;
      const s8 *menu = D_004B4B40;
      u8 *row = (u8 *)&packet;
      const s8 *units = (const s8 *)&D_005C4140;
      const u8 *loadout = (const u8 *)units;
      s32 order;
      s32 selection;
      do {
        SceneSlot *slot = (SceneSlot *)row;
        s32 points;
        slot->fighter = menu[0x1C];
        slot->costume = menu[0x1E];
        points = (s32)units[0x5C10] * 1000;
        slot->points = points;
        slot->initial_points = points;
        slot->skill_count = M2C_FIELD(loadout, const s16 *, 0x5C12);
        memcpy_00125740(row + 0x46, loadout + 0x5C14, 14);
        ++i;
        ++menu;
        row += 0x50;
        ++units;
        loadout += 0x10;
      } while (i < 2);
      order = *D_004B4B5A;
      selection = *D_004B4B63;
      switch (*D_004B4B59) {
        case 0:
          packet.fields.slots[0].order = selection;
          packet.fields.slots[1].order = 1 - selection;
          break;
        case 1:
        case 2:
          packet.fields.slots[order].order = selection;
          packet.fields.slots[1 - order].order = -1;
          break;
      }
      packet.fields.subtype = *D_004B4B5B;
      packet.fields.mode = 2;
      packet.fields.result = *D_004E05E0;
      break;
    }

    case 4: {
      s32 i = 0;
      const s8 *menu = D_004B4B40;
      u8 *row = (u8 *)&packet;
      const u8 *loadout = (const u8 *)&D_005C4140;
      s16 selection;
      do {
        SceneSlot *slot = (SceneSlot *)row;
        slot->fighter = menu[0x1C];
        slot->costume = menu[0x1E];
        slot->skill_count = M2C_FIELD(loadout, const s16 *, 0x5C12);
        memcpy_00125740(row + 0x46, loadout + 0x5C14, 14);
        ++i;
        ++menu;
        row += 0x50;
        loadout += 0x10;
      } while (i < 2);
      selection = *D_004B4B63;
      if (selection < 2) {
        packet.fields.slots[selection].order = selection;
        packet.fields.slots[1 - selection].order = -1;
      } else {
        packet.fields.slots[0].order = selection;
        packet.fields.slots[1].order = -1;
      }
      packet.fields.subtype = *D_004B4B5B;
      packet.fields.mode = 3;
      packet.fields.result = -2;
      break;
    }

    case 2:
    case 6: {
      s32 i = 0;
      const s8 *menu = D_004B4B40;
      u8 *row = (u8 *)&packet;
      const s8 *units = (const s8 *)&D_005C4140;
      const u8 *loadout = (const u8 *)units;
      do {
        SceneSlot *slot = (SceneSlot *)row;
        s32 points;
        slot->fighter = menu[0x1C];
        slot->costume = menu[0x1E];
        points = (s32)units[0x5C10] * 1000;
        slot->points = points;
        slot->initial_points = points;
        slot->skill_count = M2C_FIELD(loadout, const s16 *, 0x5C12);
        memcpy_00125740(row + 0x46, loadout + 0x5C14, 14);
        ++i;
        ++menu;
        row += 0x50;
        ++units;
        loadout += 0x10;
      } while (i < 2);
      switch (*D_004B4B59) {
        case 0:
          packet.fields.slots[0].order = 0;
          packet.fields.slots[1].order = 1;
          break;
        case 1:
          packet.fields.slots[0].order = 0;
          packet.fields.slots[1].order = -1;
          break;
        case 2:
          packet.fields.slots[0].order = -1;
          packet.fields.slots[1].order = 1;
          break;
        case 3:
          packet.fields.slots[0].order = -1;
          packet.fields.slots[1].order = -1;
          break;
      }
      packet.fields.subtype = *D_004B4B5B;
      packet.fields.mode = 1;
      packet.fields.result = *D_004E05E0;
      break;
    }

    case 5:
      memcpy_00125740(&packet, &D_0042FDC0[scenario], 0x180);
      packet.fields.slots[0].order = *D_004B4B63;
      break;
  }
  FUN_001b10d0(&packet, scenario);
}
