#include "m2c_prelude.h"

s32 FUN_001a25a0();
M2C_UNK FUN_001ef510();
M2C_UNK FUN_001ef730();
M2C_UNK FUN_0026d9c0();
s32 FUN_00288af0();
extern M2C_UNK D_00453650[];
extern M2C_UNK D_0046B8F0[];
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_0047084C;
extern s32 D_00470860;
extern u8 *D_00470870;
extern s32 D_00470898;
extern M2C_UNK D_005AA3C0[];
extern void FUN_0028bdb0();
extern void FUN_0028beb0();

typedef struct { char pad[0x1C]; void *f1C; } S;
void FUN_0028ad20(S *arg0)
{
  void *v;
  switch (D_004704F8)
  {
    case 2:

    case 3:
      break;

    default:
      return;

  }

  {
    if (FUN_00288af0(D_005AA3C0, D_004704FC, D_00453650) != 0)
    {
      D_00470860 |= 2;
      FUN_001ef510(D_00470870, 0xD680);
      D_00470870[0xD61A] = 1;
      FUN_0026d9c0(D_00470870, 0x1FD);
      if (D_00470860 & 4)
      {
        D_00470870[0xD607] = 1;
        FUN_0026d9c0(D_00470870, 0x1EA);
      }
      FUN_001ef730(D_00470870);
    }
    if (FUN_001a25a0(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0)
    {
      v = &FUN_0028bdb0;
      arg0->f1C = (v == 0) ? 0 : v;
      D_00470898 = 0;
      return;
    }
    {
      void *w = &FUN_0028beb0;
      arg0->f1C = (w == 0) ? 0 : w;
    }
  }
}

