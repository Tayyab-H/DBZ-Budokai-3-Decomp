#include "m2c_prelude.h"
M2C_UNK FUN_00226030();
M2C_UNK FUN_00243de0();
s32 count_character_animation_selector_matches();
M2C_UNK select_character_animation_variant();
typedef struct { s8 value; u8 pad[19]; } Entry;
typedef struct { s32 id; s32 variant; s32 value; } Event8;
typedef struct { u8 pad0[0x10]; s32 id; u8 pad14[4]; s16 index; u8 pad1a[0x16]; } Event1;
void FUN_001e1bd0(u8 *arg0, s32 arg1, s32 arg2)
{
 Event1 event1;
 Event8 event8;
 f32 var_f0;
 *(s32 *)(arg0 + 0x1A48) = arg1;
 *(s32 *)(arg0 + 0x1A40) = 0x44E10000;
 *(s8 *)(arg0 + 0x200F) = 0;
 if (((s32 *)(arg0 + 0x1DB8))[arg2] != 0) {
  select_character_animation_variant(arg0 + 0x650, arg2);
  event8.id = *(s32 *)(arg0 + 0x1350);
  event8.variant = arg2;
  if (**(s16 **)(arg0 + 0xBB0) != 0 && count_character_animation_selector_matches(0, 0x1B) > 0) var_f0 = 0.0f;
  else {
   u8 *base = *(u8 **)(arg0 + 0x1CF8);
   s32 index = *(s32 *)(arg0 + 0xBA4);
   var_f0 = (f32)(((Entry *)(base + 0xDD))[index].value * 1000);
  }
  event8.value = (s32)var_f0;
  FUN_00226030(8, &event8);
  event1.id = *(s32 *)(arg0 + 0x1350);
  event1.index = *(s32 *)(arg0 + 0xBA4);
  FUN_00243de0(1, &event1);
 }
}
