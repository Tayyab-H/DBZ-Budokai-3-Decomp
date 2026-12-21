#include "m2c_prelude.h"

extern void FUN_00226030(s32 event_code, const void *event_record);
void FUN_002e9ba0(s32);
void dispatch_character_state_action(void *, s32);
extern u8 *D_00470570;
extern u8 *D_0047091C;

typedef struct SceneFlags {
  u8 pad[0x8AA8];
  u32 event_flags;
} SceneFlags;

static inline void set_scene_event_flags(u32 mask)
{
  SceneFlags *scene = (SceneFlags *)D_00470570;
  if (scene != 0)
  {
    s16 all_flags = -1;
    scene->event_flags = (u32)scene->event_flags & all_flags;
    scene->event_flags |= mask;
  }
}

void FUN_002cb650(u8 *unused)
{
  s8 *new_var;
  struct { s32 enabled; u8 reserved[0xC]; } sp50;
  s8 *new_var8;
  s8 *new_var7;
  s8 *new_var4;
  s64 new_var9;
  s32 temp_a0;
  unsigned short new_var3;
  s32 temp_v1;
  s32 temp_v1_2;
  s8 *new_var5;
  u8 *temp_s1;
  s32 var_s0;
  s8 *new_var6;
  u8 *new_var2;
  new_var = D_00470570;
  temp_s1 = D_0047091C;
  new_var8 = ((s8 *) temp_s1) + 0;
  ;
  new_var[0x8AAD] = 0;
  for (var_s0 = 0, new_var8 = new_var + 0x830; var_s0 < *(s32 *)(new_var + 0x88D8); ++var_s0, new_var8 += 0x2020)
    dispatch_character_state_action(new_var8, 0);
  *((s8 *) (((s8 *) temp_s1) + 0x30)) = -1;
  temp_v1 = *((s32 *) (((s8 *) temp_s1) + 0xC));
  switch (temp_v1)
  {
    case 17:
    case 19:
    case 21:
    case 33:
      *(s16 *)(*(u8 **)temp_s1 + 0x13A4) = -2;
      break;
    case 30:
      set_scene_event_flags(0x100);
      break;
    case 31:
      set_scene_event_flags(0x200);
      break;
    case 32:
      (*(u8 **)(*(u8 **)temp_s1 + 0x1354))[0x2004] = 0;
      (*(u8 **)(*(u8 **)temp_s1 + 0x1354))[0x1FF8] = 0;
      break;
  }

  new_var6 = (s8 *) temp_s1;
  if (*(s32 *)(new_var6 + 0xC) < 6)
  {
    set_scene_event_flags(1);
    set_scene_event_flags(2);
  }
  if (*(s32 *)(new_var6 + 0xC) < 0x11)
    set_scene_event_flags(0x1000);
  if (*(s32 *)(new_var6 + 0xC) < 0x13)
    set_scene_event_flags(0x2004);
  if (*(s32 *)(new_var6 + 0xC) < 0x15)
    set_scene_event_flags(0x8);
  if (*(s32 *)(new_var6 + 0xC) < 0x17)
    set_scene_event_flags(0x40);
  if (*(s32 *)(new_var6 + 0xC) < 0x1D)
    set_scene_event_flags(0x80);
  if (*(s32 *)(new_var6 + 0xC) < 0x1E)
    set_scene_event_flags(0x200);
  new_var7 = (s8 *) temp_s1;
  if (*(s32 *)(new_var6 + 0xC) < 0x1F)
    set_scene_event_flags(0x100);
  if (*(s32 *)(new_var6 + 0xC) < 0x20)
    set_scene_event_flags(0x800);
  if (*(s32 *)(new_var6 + 0xC) < 0x21)
    set_scene_event_flags(0x400);
  ;
  temp_v1_2 = *((s32 *) (new_var6 + 0xC));
  if (temp_v1_2 == 0x15 || temp_v1_2 == 0x16)
    set_scene_event_flags(0x20);
  if (*(s32 *)(new_var6 + 0xC) == 0x21)
    set_scene_event_flags(0x3008);
  sp50.enabled = 1;
  FUN_00226030(0x27, &sp50);
  *((s8 *) (new_var7 + 0x3D)) = 0;
  temp_a0 = *((s32 *) (new_var7 + 0xC));
  if (temp_a0 >= 6)
  {
    switch (temp_a0)
    {
      case 0xD:
      case 0xE:
      case 0x10:
      case 0x18:
      case 0x19:
      case 0x1A:
      case 0x1B:
      case 0x1D:
      case 0x1E:
      case 0x11:
      case 0x13:
      case 0x15:
      case 0x21:
        *(s8 *)(new_var7 + 0x3D) = 0;
        break;
      default:
        *(s8 *)(new_var7 + 0x3D) = 1;
        break;
    }
  }
  if ((*((s8 *) (new_var7 + 0x3D))) != 0)
  {
    FUN_002e9ba0(1);
  }
}











