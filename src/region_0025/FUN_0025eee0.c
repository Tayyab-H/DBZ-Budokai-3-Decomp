#include "m2c_prelude.h"

void FUN_0020ee10(s8 a, s32 b);
void FUN_0020f1d0(s8 a, f32 b);
void FUN_0020f290(s8 a, s32 b, s32 c);
extern s8 D_004703F4;
extern u8 *D_00470570;
extern void FUN_0025ee10();

typedef struct {
  u8 pad0[0x10];
  void *fn;
  u8 pad14[0x2A - 0x14];
  s8 id;
  u8 pad2b;
  f32 cur;
  f32 end;
} Obj;

static inline f32 GetScale(void)
{
  if (D_00470570 != 0) {
    return *(f32 *)(D_00470570 + 0x88F0);
  }
  return D_004703F4 != 3 ? 1.0f : 1.2f;
}

s32 FUN_0025eee0(Obj *arg0, u8 *arg1)
{
  s32 *p = *(s32 **)(arg1 + 0x2C);
  s32 b = p[1];
  s32 c = p[0];
  s32 flag;

  arg0->id = p[2];
  arg0->cur = -GetScale();
  arg0->end = (f32)c;
  arg0->fn = FUN_0025ee10;
  FUN_0020f290(arg0->id, b, c);
  FUN_0020f1d0(arg0->id, 0.0f);
  flag = D_00470570 != 0 ? *(s32 *)(D_00470570 + 0x88EC) : 0;
  if (flag == 0) {
    if (arg0->end != -1.0f) {
      arg0->cur += GetScale();
      if (!(arg0->cur < arg0->end)) {
        arg0->fn = 0;
        return 1;
      }
    }
    FUN_0020ee10(arg0->id, 1);
  }
  return 3;
}
