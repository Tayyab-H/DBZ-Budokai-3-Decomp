#include "m2c_prelude.h"

M2C_UNK FUN_001a8770();
M2C_UNK FUN_00226030();
M2C_UNK dispatch_character_audio_fade_mode();
M2C_UNK dispatch_character_operation_callback();
M2C_UNK memset_001258f8();
s8 select_character_audio_variant_and_request();
extern u8 *D_00470570;

typedef struct Sp40 {
  u8 pad0[0x20];
  s32 f20;
  s32 f24;
  u8 pad1[0x8];
  s32 f30;
  u8 pad2[0x1C];
} Sp40;

void FUN_001ae890(void)
{
  Sp40 sp40;
  struct { s32 v; u8 pad[0xC]; } sp30;
  unsigned long temp_s1;
  u8 *temp_s0;
  temp_s0 = D_00470570;
  temp_s1 = *((s32 *) (((s8 *) temp_s0) + 0x88F8));
  *((s32 *) (((s8 *) temp_s0) + 0x88F8)) = 3;
  *((s32 *) (((s8 *) temp_s0) + 0x890C)) = 0;
  *((s32 *) (((s8 *) temp_s0) + 0x8910)) = 0;
  *((s8 *) (((s8 *) temp_s0) + 0x8AAE)) = 1;
  *((s8 *) (((s8 *) temp_s0) + 0x8AAF)) = 1;
  memset_001258f8(&sp40, 0, 0x50, temp_s0 + 0x88F8);
  ;
  sp40.f30 = 1;
  sp40.f20 = 0;
  sp40.f24 = 0;
  FUN_001a8770(1, &sp40);
  if (temp_s1)
  {
    dispatch_character_operation_callback(2, 0);
  }
  sp30.v = 1;
  FUN_00226030(0x27, &sp30);
  FUN_00226030(0x13, (void *) 0);
  dispatch_character_audio_fade_mode(*((s16 *) (((s8 *) temp_s0) + 0x7E6)));
  *((s8 *) (((s8 *) temp_s0) + 0x8AB7)) = select_character_audio_variant_and_request(0, -1);
}



