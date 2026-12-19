#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
s32 FUN_001a2010(s32,s32,s32);
void FUN_002880b0(s32);
void FUN_00288870(s32);
extern void FUN_0028ddf0();
extern void FUN_00289e80();
extern void FUN_0028dda0();
extern void FUN_0028ddb0();
#define D_0028DDA0 FUN_0028dda0
#define D_0028DDB0 FUN_0028ddb0
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470858;
extern u8 *D_0047088C;
extern M2C_UNK *D_00470894;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[], D_00493086[], D_0049308A[], D_004930EA[];
extern f32 D_004E0614[];
extern void FUN_0028a300();

void FUN_0028a480(u8 *arg0)
{
  u8 *dest;
  M2C_UNK *p4;
  M2C_UNK *p;
  M2C_UNK *p2;
  M2C_UNK *p3;
  s32 buttons;
  s32 nav;
  FUN_002880b0(D_00470854);
  buttons = (*D_00492FCE) | (*D_00493086);
  if (buttons & 0x1000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 5, 0);
    }
    D_00470858 = 2;
    FUN_00288870(-1);
    dest = D_0047088C;
    if (FUN_0028ddb0 == 0)
    {
      p = 0;
    }
    else
    {
      p = FUN_0028ddb0;
    }
    *((M2C_UNK **) (dest + 0x1C)) = p;
    D_00470894 = FUN_0028dda0;
  }
  else
  {
    if (buttons & 0x4000)
    {
      if (D_00470854 != 0)
      {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 5, 0);
        }
        D_00470858 = 2;
        FUN_00288870(-1);
        dest = D_0047088C;
        if (FUN_0028ddb0 == 0)
        {
          p2 = 0;
        }
        else
        {
          p2 = FUN_0028ddb0;
        }
        *((M2C_UNK **) (dest + 0x1C)) = p2;
        D_00470894 = FUN_0028dda0;
      }
      else
      {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 3, 0);
        }
        if (FUN_001a2010(D_0047084C, 0, 1))
        {
          FUN_00288870(4);
          if (FUN_0028ddf0 == 0) p4 = 0;
          else p4 = FUN_0028ddf0;
          *((M2C_UNK **) (arg0 + 0x1C)) = p4;
          D_00470894 = FUN_00289e80;
        }
        else
        {
          FUN_00288870(0x20);
          if (FUN_0028a300 == 0)
          {
            p3 = 0;
          }
          else
          {
            p3 = FUN_0028a300;
          }
          *((M2C_UNK **) (arg0 + 0x1C)) = p3;
        }
        return;
      }
    }
    else
    {
      nav = (((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA))) & 0x50;
      switch (nav)
      {
        case 0x10:

        case 0x40:
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 2, 0);
        }
          D_00470854 ^= 1;
          break;

        default:
          return;

      }

    }
  }
}



