#include "dialog_tcb.h"
#include "dialog_tables.h"

s16 FUN_002f03b0(void *);
void FUN_002f03e0(void);
void FUN_003077e0(void *);
extern s8 D_004B4B63[];
extern void FUN_003083e0(void *);

typedef struct { s32 pad0[2]; u8 *h8; s32 pad[1]; void *h10; s32 pad2[11]; s32 h40; } S0;

static inline u8 mkf(u8 a, u8 b) { return a | b; }

void FUN_00307e40(void *arg0)
{
  S0 *s;
  void *v;
  u8 z;
  s = *(S0 **)((s8 *)arg0 + 0x30);
  FUN_003077e0(s);
  if (FUN_002f03b0(s->h10) >= 6) {
    FUN_002f03e0();
    z = 0;
    s->h10 = 0;
    z |= D_004B4B63[0] ? 4 : 2;
    s->h8 = FUN_0027e2d0(5, z, 1, -1, DIALOG_SELECTION_BYTE(D_005C4126, 0), 0, 0, 3);
    s->h40 = 0x42200000;
    v = (void *)FUN_003083e0;
    if (v == 0) v = 0;
    *(void **)((s8 *)arg0 + 0x1C) = v;
  }
}
