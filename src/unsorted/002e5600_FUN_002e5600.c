#include "m2c_prelude.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
} SofdecParams;

s32 create_sofdec_playback_slot(SofdecParams *);
extern s32 D_0046FD5C;
extern void FUN_002e54a0();

void FUN_002e5600(void *arg0)
{
  SofdecParams params;
  volatile int new_var;
  void *var_v1;
  params.unk4 = 1;
  params.unk0 = 0;
  params.unk8 = 0x1C2000;
  params.unkC = 0x400;
  params.unk10 = 0x200;
  params.unk14 = 3;
  params.unk18 = -1;
  params.unk20 = 0x60;
  params.unk1C = D_0046FD5C;
  *((s32 *) (((s8 *) arg0) + 0x30)) = create_sofdec_playback_slot(&params);
  var_v1 = &FUN_002e54a0;
  if ((&FUN_002e54a0) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((void **) (((s8 *) arg0) + 0x1C)) = var_v1;
}

