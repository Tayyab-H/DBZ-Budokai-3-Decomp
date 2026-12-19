#include "m2c_prelude.h"

typedef struct { s32 id; s32 lvl; s32 val; } E;
extern E D_004693C0[];

s32 FUN_001e1b40(u8 *arg0)
{
  s32 lv = *(s32 *)(arg0 + 0xBA4);
  E *e = D_004693C0;
  s32 id = *(s32 *)(arg0 + 0x1CFC);
  s32 r;
  if (lv >= 0) goto test;
  if (lv) goto test;
  goto test;
loop:
  if (id == e->id && lv >= e->lvl) { r = e->val; goto done; }
  e++;
test:
  if (e->id != -1) goto loop;
  r = 0;
done:
  if (r == 2) return 0;
  return (*(s8 *)(arg0 + 0x2016) != 0) ^ 1;
}
