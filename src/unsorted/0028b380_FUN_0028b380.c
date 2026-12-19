#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
typedef void (*TaskCallback)();
extern void FUN_0028b270(u8 *);
extern void FUN_0028c580(u8 *);
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void initialize_runtime_context(u8 *);
extern void FUN_001efdb0(u8 *, u8 *);
extern void FUN_001ef880(void *, void *);
extern void FUN_001ef730(u8 *);
extern u32 advance_pseudorandom_state(s32);
extern const char D_0046B9F8[];
extern u8 D_004B4B40[];
extern u8 D_00470840[8];
extern u8 D_00470841, D_00470842, D_00470843, D_00470845, D_00470846, D_00470847;
extern u8 *D_00470870, *D_004708A0;
extern s32 D_00470864, D_00470868;
s32 FUN_00143f20(s32,s32,f32);
s32 FUN_001a2010(s32,s32,s32);
void FUN_002880b0(s32);
void FUN_00288870(s32);
extern void FUN_0028ddf0(void *);
extern void FUN_0028dda0(void);
extern void FUN_0028ddb0(void *);
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470858;
extern u8 *D_0047088C;
extern TaskCallback D_00470894;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[], D_00493086[], D_0049308A[], D_004930EA[];
extern f32 D_004E0614[];

void FUN_0028b380(u8 *arg0)
{
  u8 *dest;
  TaskCallback p4;
  TaskCallback p;
  TaskCallback p2;
  TaskCallback p3;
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
    *((TaskCallback *) (dest + 0x1C)) = p;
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
        *((TaskCallback *) (dest + 0x1C)) = p2;
        D_00470894 = FUN_0028dda0;
      }
      else
      {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 3, 0);
        }
        D_004708A0 = allocate_pool_block(0xD680, 0, D_0046B9F8, 0x8B8);
        initialize_runtime_context(D_004B4B40);
        FUN_001efdb0(D_004708A0, D_004B4B40);
        D_004708A0[0x30] = D_00470847;
        D_004708A0[0x31] = D_00470846;
        D_004708A0[0x32] = D_00470845;
        D_004708A0[0x33] = D_00470843;
        D_004708A0[0x34] = D_00470842;
        D_004708A0[0x35] = D_00470841;
        *(u16 *)(D_004708A0 + 0x36) = (u16)advance_pseudorandom_state(D_00470841 & 0x1f);
        *(u32 *)(D_004708A0 + 0x38) = advance_pseudorandom_state(D_00470842 & 0x1f);
        *(u32 *)(D_004708A0 + 0x3C) = advance_pseudorandom_state(D_00470845 & 0x1f);
        *(u32 *)(D_004708A0 + 0x50) = 0;
        FUN_001ef880(D_004708A0, D_00470840);
        FUN_001ef730(D_004708A0);
        D_00470870 = D_004708A0;
        if (FUN_001a2010(D_0047084C, 0, 1))
        {
          FUN_00288870(4);
          if (FUN_0028ddf0 == 0) p4 = 0;
          else p4 = FUN_0028ddf0;
          *((TaskCallback *) (arg0 + 0x1C)) = p4;
          D_00470858 = 3;
          D_00470894 = FUN_0028c580;
          D_00470854 = 1;
        }
        else
        {
          D_00470864 = 0;
          D_00470868 = 0;
          FUN_00288870(0x20);
          if (FUN_0028b270 == 0)
          {
            p3 = 0;
          }
          else
          {
            p3 = FUN_0028b270;
          }
          *((TaskCallback *) (arg0 + 0x1C)) = p3;
        }
      }
      return;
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
