#include "m2c_prelude.h"
typedef struct A { s32 *unk_0; u8 pad_4[0xc]; s32 unk_10; u8 pad_14[4]; void *unk_18; struct B *unk_1C; } A;
typedef struct B { u8 pad_0[4]; s16 unk_4; u8 pad_6[0x3a]; u8 *unk_40; } B;
typedef struct C { u8 pad_0[0x2c]; s32 *unk_2C; } C;

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
extern u8 D_005AB610[];

s32 FUN_002a4ad0(A *arg0, C *arg1)
{
  s32 *v1 = arg1->unk_2C;
  B *s2 = arg0->unk_1C;
  s32 *a1p = arg0->unk_0;
  s32 idx = v1[1];
  void **s4;
  s32 s1;
  u8 *s0;
  if (s2->unk_4 != 3)
    return 3;
  arg0->unk_10 = 0;
  s0 = s2->unk_40;
  s4 = (void **)(idx * 0x18 + (D_005AB610 + *a1p * 0xF0));
  s1 = *(s32 *)(s0 + 0x50);
  if (s4[0] != 0) {
    release_file_work_reference(s4[0]);
    s4[0] = 0;
  }
  s4[0] = s0;
  s4[1] = (void *)s1;
  s2->unk_40 = 0;
  release_file_request(s2, 0);
  if (arg0->unk_18 != 0)
    release_file_request(arg0->unk_18, 0);
  arg0->unk_18 = 0;
  arg0->unk_1C = 0;
  return 1;
}
