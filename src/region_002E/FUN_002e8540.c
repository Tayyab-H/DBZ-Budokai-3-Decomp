#include "m2c_prelude.h"

extern u16 D_00456FD0[];
extern u16 D_00457000[];
extern u16 D_00457030[];
extern u16 D_00457060[];
extern u16 D_00457090[];
extern u16 D_004570C0[];
extern u16 D_004570F0[];
extern s16 D_0046B560[];
extern u8 D_005C4140[];

typedef struct {
  f32 f0;
  s32 f4;
  s32 f8;
  s32 fC;
  s16 f10, f12, f14, f16, f18, f1A, f1C, f1E, f20, pad22;
  s32 f24, f28, f2C, f30;
  s16 f34[8];
  s16 f44, f46, f48, f4A, f4C, pad4E;
} Ent;

void FUN_002e8540(s8 *arg0, s32 arg1, s16 arg2)
{
  Ent *e = (Ent *) (D_005C4140 + (arg1 & 0xFF) * 0x50 + 0x5C50);
  f32 v;
  if (arg1 != 0)
  {
    v = 15.0f;
  }
  else
  {
    v = -15.0f;
  }
  e->f0 = v;
  e->f4 = 0;
  e->f8 = 0;
  e->fC = 0x3F800000;
  e->f10 = D_0046B560[arg0[0xB60]];
  e->f12 = arg0[0xB61];
  e->f14 = 0;
  e->f16 = 0;
  e->f18 = 8;
  e->f1A = arg2;
  e->f1C = D_004570F0[arg0[0xB6B]];
  e->f1E = 1;
  e->f20 = 0;
  e->f24 = D_00456FD0[arg0[0xB65]] + 0xBB8;
  e->f28 = D_00456FD0[arg0[0xB65]] + 0xBB8;
  e->f2C = -1;
  e->f30 = 0x1B58;
  e->f34[0] = *(s16 *) (arg0 + 0xB70);
  e->f34[1] = *(s16 *) (arg0 + 0xB72);
  e->f34[2] = *(s16 *) (arg0 + 0xB74);
  e->f34[3] = *(s16 *) (arg0 + 0xB76);
  e->f34[4] = *(s16 *) (arg0 + 0xB78);
  e->f34[5] = *(s16 *) (arg0 + 0xB7A);
  e->f34[6] = *(s16 *) (arg0 + 0xB7C);
  e->f34[7] = *(s16 *) (arg0 + 0xB7E);
  e->f44 = D_00457030[arg0[0xB67]];
  e->f46 = D_00457060[arg0[0xB68]];
  e->f48 = D_00457090[arg0[0xB69]];
  e->f4A = D_00457000[arg0[0xB66]];
  e->f4C = D_004570C0[arg0[0xB6A]];
}




