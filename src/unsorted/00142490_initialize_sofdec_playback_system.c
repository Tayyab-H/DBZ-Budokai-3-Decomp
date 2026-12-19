#include "m2c_prelude.h"

typedef struct { float f0; s32 a; u32 b; s32 c; s32 pad[4]; } SfdCfg;
typedef struct { s32 x; s32 pad[65]; } SfdEnt;

void initialize_mwsfd_runtime(SfdCfg *);
void memset_001258f8(void *, s32, s32);
extern s8 D_00470318[1];
extern s32 D_0047031C;
extern s8 D_004703F4;
extern SfdEnt D_0047E0A0[];

void initialize_sofdec_playback_system(void)
{
  SfdCfg cfg;
  s32 i;
  memset_001258f8(&cfg, 0, 0x20);
  if (D_004703F4 != 3)
  {
    cfg.f0 = 59.94f;
  }
  else
  {
    cfg.f0 = 50.0f;
  }
  cfg.a = 1;
  cfg.b = 1;
  cfg.c = 0;
  initialize_mwsfd_runtime(&cfg);
  for (i = 0; i < 1; i++)
  {
    D_0047E0A0[i].x = 0;
    D_00470318[i] = i;
  }

  D_0047031C = 1;
}

