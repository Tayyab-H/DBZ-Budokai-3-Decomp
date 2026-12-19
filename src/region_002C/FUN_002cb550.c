#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002cb550 (.L002CB638). */

M2C_UNK FUN_00226030();
M2C_UNK FUN_002e9be0();
M2C_UNK select_character_audio_variant_and_request();
extern void (*D_004564A0[])(void *);
extern s32 (*D_004564E0[])(void);
extern void *D_00470570;
extern void *D_0047091C;

void FUN_002cb550(void)
{
  s32 temp_v0;
  void *temp_s0;
  temp_s0 = D_0047091C;
  if ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) != 0)
  {
    FUN_002e9be0(0);
  }
  else
  {
    FUN_002e9be0(1);
  }
  temp_v0 = D_004564E0[*((s32 *) (((s8 *) temp_s0) + 0xC))]();
  switch (temp_v0)
  {
    case 1:
      FUN_00226030(0x23, 0);
      select_character_audio_variant_and_request(0xB, 0);

    case 2:
      temp_s0 = D_0047091C;
      if (temp_s0 != ((void *) 0))
    {
      *((s32 *) (((s8 *) temp_s0) + 8)) = 2;
      *((f32 *) (((s8 *) temp_s0) + 0x1C)) = (f32) (-(*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
      *((s32 *) (((s8 *) temp_s0) + 0x18)) = 0;
      D_004564A0[*((s32 *) (((s8 *) temp_s0) + 8))](temp_s0);
    }

  }

}


