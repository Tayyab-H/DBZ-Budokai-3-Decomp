#include "m2c_prelude.h"

void FUN_002a0d50(s32);
s32 FUN_002a13b0(void);
void FUN_002a13c0(s32);
s32 FUN_002b4c80(s32);
void FUN_002b4cc0(s32, void *);
void FUN_002b5210(void);
void retire_tcb_record(s32);
extern u8 *D_004708D0;
extern s16 *D_005AA604[];

typedef struct { s32 n; s32 v[7]; } Buf;

void FUN_002a56a0(void)
{
  Buf buf;
  u8 *s0 = D_004708D0;
  s32 i;
  if (FUN_002b4c80(0) >= 9)
  {
    FUN_002a0d50(1);
    FUN_002a13c0(FUN_002a13b0() + 1);
    FUN_002b4cc0(0, &buf);
    FUN_002b5210();
    i = 0;
    if (i < buf.n) {
      s32 *p = &buf.n;
      s16 *q = D_005AA604[0];
      do {
        i++;
        q[0x8F8] = p[1];
        p++;
        q++;
      } while (i < buf.n);
    }
    if (i < 7) {
      s16 *q = D_005AA604[0] + i;
      do {
        i++;
        q[0x8F8] = -1;
        q++;
      } while (i < 7);
    }
    retire_tcb_record(*(s32 *)(s0 + 0x9C));
    *(s32 *)(s0 + 0x9C) = 0;
  }
}
