#include "m2c_prelude.h"

void FUN_0020da10(s32);
void FUN_0020f870(s32);
void *memset_001258f8(void *, s32, u32);
extern void *D_0046FDCC;
extern void *D_00568B90[];
extern s32 D_00568B94[];
extern void *D_00568C10[];
extern void *D_00568C14[];

void FUN_00215900(void)
{
    memset_001258f8(D_0046FDCC, 0, 0xA0);
    memset_001258f8(D_00568B90, 0, 0x80);
    memset_001258f8(D_00568C10, 0, 0x80);
    D_00568B94[0] = 0;
    D_00568B90[0] = D_00568C10;
    D_00568C14[0] = D_00568B90;
    D_00568C10[0] = 0;
    FUN_0020f870(-1);
    FUN_0020da10(-1);
}
