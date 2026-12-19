#include "m2c_prelude.h"

s32 match_character_script_input_button_mask(void *arg0, s64 arg1, s32 arg2)
{
 s64 mask = (s16)arg1;
 s32 a, b, c, d;
 switch(mask) {
 case 1:
 a = *((s32 *)((s8 *)arg0 + 0x48));
 if (a == 1) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5) return 1;
 break;
 case 2:
 a = *((s32 *)((s8 *)arg0 + 0x4c));
 if (a == 1) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5) return 1;
 break;
 case 4:
 a = *((s32 *)((s8 *)arg0 + 0x50));
 if (a == 1) {
 return 1;
 }
 break;
 case 8:
 a = *((s32 *)((s8 *)arg0 + 0x54));
 if (a == 1) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5) return 1;
 break;
 case 3:
 a = *((s32 *)((s8 *)arg0 + 0x48));
 if (a == 1) {
 b = *((s32 *)((s8 *)arg0 + 0x4c));
 if (b > 0 && b < 5) {
 return 1;
 }
 }
 b = *((s32 *)((s8 *)arg0 + 0x4c));
 if (b == 1 && a > 0 && a < 5) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5 && b > 0 && b < 5) return 1;
 break;
 case 5:
 a = *((s32 *)((s8 *)arg0 + 0x48));
 if (a == 1) {
 b = *((s32 *)((s8 *)arg0 + 0x50));
 if (b > 0 && b < 5) {
 return 1;
 }
 }
 b = *((s32 *)((s8 *)arg0 + 0x50));
 if (b == 1 && a > 0 && a < 5) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5 && b > 0 && b < 5) return 1;
 break;
 case 6:
 a = *((s32 *)((s8 *)arg0 + 0x4c));
 if (a == 1) {
 b = *((s32 *)((s8 *)arg0 + 0x50));
 if (b > 0 && b < 5) {
 return 1;
 }
 }
 b = *((s32 *)((s8 *)arg0 + 0x50));
 if (b == 1 && a > 0 && a < 5) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5 && b > 0 && b < 5) return 1;
 break;
 case 7:
 a = *((s32 *)((s8 *)arg0 + 0x48));
 if (a == 1) {
 b = *((s32 *)((s8 *)arg0 + 0x4c));
 if (b > 0 && b < 5) {
 c = *((s32 *)((s8 *)arg0 + 0x50));
 if (c > 0 && c < 5) {
 return 1;
 }
 }
 }
 b = *((s32 *)((s8 *)arg0 + 0x4c));
 if (b == 1 && a > 0 && a < 5) {
 c = *((s32 *)((s8 *)arg0 + 0x50));
 if (c > 0 && c < 5) {
 return 1;
 }
 }
 c = *((s32 *)((s8 *)arg0 + 0x50));
 if (c == 1 && a > 0 && a < 5 && b > 0 && b < 5) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5 && b > 0 && b < 5 && c > 0 && c < 5) return 1;
 break;
 case 15:
 a = *((s32 *)((s8 *)arg0 + 0x48));
 if (a == 1) {
 b = *((s32 *)((s8 *)arg0 + 0x4c));
 if (b > 0 && b < 5) {
 c = *((s32 *)((s8 *)arg0 + 0x50));
 if (c > 0 && c < 5) {
 d = *((s32 *)((s8 *)arg0 + 0x54));
 if (d > 0 && d < 5) {
 return 1;
 }
 }
 }
 }
 b = *((s32 *)((s8 *)arg0 + 0x4c));
 if (b == 1 && a > 0 && a < 5) {
 c = *((s32 *)((s8 *)arg0 + 0x50));
 if (c > 0 && c < 5) {
 d = *((s32 *)((s8 *)arg0 + 0x54));
 if (d > 0 && d < 5) {
 return 1;
 }
 }
 }
 c = *((s32 *)((s8 *)arg0 + 0x50));
 if (c == 1 && a > 0 && a < 5 && b > 0 && b < 5) {
 d = *((s32 *)((s8 *)arg0 + 0x54));
 if (d > 0 && d < 5) {
 return 1;
 }
 }
 d = *((s32 *)((s8 *)arg0 + 0x54));
 if (d == 1 && a > 0 && a < 5 && b > 0 && b < 5 && c > 0 && c < 5) {
 return 1;
 }
 if (arg2 != 0 && a > 0 && a < 5 && b > 0 && b < 5 && c > 0 && c < 5 && d > 0 && d < 5) return 1;
 break;
 default: break;
 }
 return 0;
}
