#include "m2c_prelude.h"
typedef struct { s16 x[28]; } Params;
s32 FUN_0022bf80(s32);
void FUN_0028eb80(s32, void *);
void FUN_0028eb90(s32, float, float);
void FUN_0028ee90(void *, void *, void *, void *, Params *, s32, s32, s32);
s32 register_tcb(void (*)(), s32, s32, s32, s32, void *);
extern Params D_00454190;
extern s16 D_00453F10[];
extern u8 *D_004708BC;
extern u8 D_004DFB19[];
extern u8 D_0046EA18[];
extern void FUN_0029b130();
extern void FUN_0029ba80();

void FUN_0029c110(u8 *arg0)
{
  Params p;
  s32 flag;
  void (*cb)();
  if (FUN_0022bf80(*((s32 *) (D_004708BC + 0x90))) == 0xFF)
  {
    cb = 0;
    p = D_00454190;
    if (((*D_00453F10) != (-1)) && (D_004DFB19[*D_00453F10] == 0))
    {
      p.x[18] = 0x2A;
    }
    else
    {
      *((s32 *) (D_004708BC + 0x60)) = register_tcb(FUN_0029b130, 0, 0x8014, 2, 0x10000, D_0046EA18);
    }
    FUN_0028ee90(D_004708BC + 0x10, D_004708BC + 0x64, D_004708BC + 0x68, D_004708BC + 0x6C, &p, 0x8000, 0x10000, 0x200000);
    FUN_0028eb90(*((s32 *) (D_004708BC + 0x58)), 0.0f, 0.0f);
    flag = ((*D_00453F10) != (-1)) ? (D_004DFB19[*D_00453F10]) : (0);
    if (flag == 0)
    {
      FUN_0028eb80(*((s32 *) (D_004708BC + 0x58)), D_004708BC + 0xC0);
    }
    else
    {
      FUN_0028eb80(*((s32 *) (D_004708BC + 0x58)), 0);
    }
    cb = FUN_0029ba80;
    *((s32 *) (D_004708BC + 0xB4)) = 0;
    *((s32 *) (D_004708BC + 0xB8)) = 0;
    if (cb == 0) cb = 0;
    else cb = FUN_0029ba80;
    *((void (**)()) (arg0 + 0x1C)) = cb;
  }
}

