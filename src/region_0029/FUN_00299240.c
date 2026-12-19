#include "m2c_prelude.h"
M2C_UNK FUN_001f0660();
M2C_UNK FUN_002a9460();
M2C_UNK FUN_002bfcf0();
f32 MEM_CopySq_0011f680(f32, f32);
M2C_UNK clear_mode_runtime_word_004708a4();
M2C_UNK clear_mode_runtime_word_004708b4();
f32 length_xyz(void *);
M2C_UNK memset_001258f8();
typedef union { s128 q; f32 f[4]; } Vec;
extern Vec D_00453D90;
extern u8 D_004E6560[];
extern s8 D_00511450[];
extern u8 D_005AA550[];
extern u8 *D_005AA604[];
extern s32 D_005AA664[];
extern s32 D_005AA668[];
extern s32 D_005AA670[];
extern s32 D_005AA680[];
extern s32 D_005AA684[];
extern f32 D_005AA688[];
extern s32 D_005AA68C[];
extern s32 D_005AA690[];
extern s32 D_005AA694[];
extern s32 D_005AA698[];
extern s32 D_005AA69C[];
void FUN_00299240(s32 arg0)
{
 Vec v;
 memset_001258f8(D_005AA550, 0, 0xE30);
 clear_mode_runtime_word_004708b4();
 clear_mode_runtime_word_004708a4();
 FUN_002bfcf0();
 FUN_001f0660();
 *D_00511450 = arg0;
 *D_005AA604 = D_004E6560 + arg0 * 0x1210 + 0x80;
 v = D_00453D90;
 *D_005AA680 = 0;
 *D_005AA684 = 0;
 *D_005AA688 = length_xyz(&v);
 *D_005AA69C = 0x3F800000;
 *D_005AA68C = 0;
 *D_005AA690 = 0;
 *D_005AA694 = 0;
 *D_005AA698 = 0;
 *D_005AA664 = 0;
 {
 f32 angle = MEM_CopySq_0011f680(v.f[1], v.f[2]);
 *D_005AA670 = 0;
 *D_005AA668 = -((s32)((32768.0f * angle) / 3.141592f));
 }
 FUN_002a9460(*D_005AA604 + 0x11C0, *(s32 *)(*D_005AA604 + 0x11D0));
}
