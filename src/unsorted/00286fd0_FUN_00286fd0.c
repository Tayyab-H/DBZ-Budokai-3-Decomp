#include "m2c_prelude.h"

typedef struct PlaybackConfig {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
} PlaybackConfig;

s32 create_sofdec_playback_slot(PlaybackConfig *);
extern s32 D_0046FD5C;
extern void FUN_00286e70();

void FUN_00286fd0(void *arg0)
{
  PlaybackConfig config;
  void *callback;
  volatile int new_var;
  config.unk4 = 1;
  config.unk0 = 0;
  config.unk8 = 0x1C2000;
  config.unkC = 0x400;
  config.unk10 = 0x200;
  config.unk14 = 3;
  config.unk18 = -1;
  config.unk20 = 0x60;
  config.unk1C = D_0046FD5C;
  *((s32 *) (((u8 *) arg0) + 0x30)) = create_sofdec_playback_slot(&config);
  callback = FUN_00286e70;
  if (callback == 0)
  {
    callback = 0;
  }
  *((void **) (((u8 *) arg0) + 0x1C)) = callback;
}

