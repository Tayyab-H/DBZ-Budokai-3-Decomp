#include "m2c_prelude.h"
s32 FUN_001a2150(s32,s32,void*,void*,s32);
s32 FUN_001a25a0(s32,s32,void*,void*,s32);
void FUN_00288870(s32);
extern char D_0046B8F0[],D_0046BA10[],D_005AA3C0[];
extern s32 D_00470048,D_004704F8,D_0047084C,D_00470860,D_00470898;
extern u8 *D_00470870;
extern void FUN_0028ad20(),FUN_0028ae60(),FUN_0028bdb0(),FUN_0028beb0();
typedef void (*Callback)();
void FUN_0028c0f0(u8 *arg0)
{
  Callback cb;
  switch (D_004704F8)
  {
    case 2:
      goto mode2;

    case 3:
      cb = FUN_0028bdb0;
      cb = (cb == 0) ? 0 : cb;
      *((Callback *) (arg0 + 0x1c)) = cb;
      D_00470898 = 0;
      break;

    default:
      return;
      mode2:
    if (D_00470048 == 0)
    {
      D_00470860 = 0;
      FUN_00288870(0x11);
      if (!FUN_001a2150(D_0047084C, 0, D_0046BA10, D_005AA3C0, 6))
      {
        cb = FUN_0028ae60;
        cb = (cb == 0) ? 0 : cb;
        *((Callback *) (arg0 + 0x1c)) = cb;
        return;
      }
      else
      {
        if (!FUN_001a2150(D_0047084C, 0, D_0046BA10, D_005AA3C0, 6))
        {
          cb = FUN_0028ad20;
          if (FUN_0028ad20 == 0)
          {
            cb = 0;
          }
          *((Callback *) (arg0 + 0x1c)) = cb;
          return;
        }
      }
      return;
    }
    else
    {
      if (FUN_001a25a0(D_0047084C, 0, D_0046B8F0, D_00470870, 0xd680))
      {
        cb = FUN_0028bdb0;
        cb = (cb == 0) ? 0 : cb;
        *((Callback *) (arg0 + 0x1c)) = cb;
        D_00470898 = 0;
      }
      else
      {
        cb = FUN_0028beb0;
        cb = (cb == 0) ? 0 : cb;
        *((Callback *) (arg0 + 0x1c)) = cb;
      }
    }

      break;

  }

}


