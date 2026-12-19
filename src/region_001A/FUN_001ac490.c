#include "m2c_prelude.h"
extern u8 *D_00470570;
extern s8 D_004B4B5A[];
void FUN_001ac490(u8 *arg0)
{
u8 *base = D_00470570;
u8 *temp_t2 = base + *D_004B4B5A * 0x2020;
u8 *temp_a3 = base + *D_004B4B5A * 0x48 + 0x897E;
u8 *temp_a2 = base + (1 - *D_004B4B5A) * 0x48 + 0x897E;
*(s32 *)(arg0 + 16) = *(s16 *)(temp_a2 + 8);
*(s32 *)(arg0 + 20) = *(s16 *)(temp_a2 + 6);
*(s32 *)(arg0 + 24) = *(s16 *)(temp_a2 + 10);
*(s32 *)(arg0 + 0x1C) = (s32)*(float *)(temp_t2 + 0x1FF0);
*(s32 *)(arg0 + 0x20) = (s32)*(float *)(temp_t2 + 0x2000);
*(s32 *)(arg0 + 36) = *(s16 *)(temp_a3 + 12);
*(s32 *)(arg0 + 40) = *(s16 *)(temp_a3 + 14);
*(s32 *)(arg0 + 44) = *(s16 *)(temp_a3 + 16);
*(s32 *)(arg0 + 48) = *(s16 *)(temp_a3 + 18);
*(s32 *)(arg0 + 52) = *(s16 *)(temp_a3 + 20);
*(s32 *)(arg0 + 56) = *(s16 *)(temp_a3 + 22);
*(s32 *)(arg0 + 60) = *(s16 *)(temp_a3 + 24);
*(s32 *)(arg0 + 0x40) = (s32)*(float *)(base + 0x8908) / 60;
*(s32 *)(arg0 + 68) = *(s16 *)(temp_a3 + 26);
*(s32 *)(arg0 + 72) = *(s16 *)(temp_a3 + 30);
*(s32 *)(arg0 + 76) = *(s16 *)(temp_a3 + 32);
*(s32 *)(arg0 + 80) = *(s16 *)(temp_a3 + 34);
*(s32 *)(arg0 + 84) = *(s16 *)(temp_a3 + 36);
*(s32 *)(arg0 + 88) = *(s16 *)(temp_a2 + 38);
*(s32 *)(arg0 + 92) = *(s16 *)(temp_a3 + 40);
*(s32 *)(arg0 + 96) = *(s16 *)(temp_a3 + 42);
*(s32 *)(arg0 + 100) = *(s16 *)(temp_a3 + 44);
*(s32 *)(arg0 + 104) = *(s16 *)(temp_a3 + 46);
*(s32 *)(arg0 + 0x6C) = 0;
if (*(s16 *)(temp_a3 + 0x32)) *(s32 *)(arg0 + 0x6C) = 1;
if (*(s16 *)(temp_a3 + 0x36)) *(s32 *)(arg0 + 0x6C) = 2;
if (*(s16 *)(temp_a3 + 0x34)) *(s32 *)(arg0 + 0x6C) = 3;
*(s32 *)(arg0 + 112) = *(s16 *)(temp_a3 + 58);
*(s32 *)(arg0 + 116) = *(s16 *)(temp_a3 + 62);
*(s32 *)(arg0 + 120) = *(s16 *)(temp_a3 + 60);
*(s32 *)(arg0 + 124) = *(s16 *)(temp_a3 + 56);
*(s32 *)(arg0 + 128) = *(s16 *)(temp_a3 + 64);
*(s32 *)(arg0 + 132) = *(s16 *)(temp_a3 + 66);
*(s32 *)(arg0 + 136) = *(s16 *)(temp_a3 + 68);
}
