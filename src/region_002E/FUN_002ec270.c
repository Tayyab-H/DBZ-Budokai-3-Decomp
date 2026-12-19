#include "m2c_prelude.h"
s16 FUN_0027dae0(void *);
M2C_UNK FUN_0027daf0();
M2C_UNK FUN_002ebac0();
M2C_UNK FUN_002ebbd0();
extern M2C_UNK D_002EBFB0[];
extern s32 *D_00455760[];
extern f32 D_004703BC;
void FUN_002ec270(u8 *arg0)
{
  struct 
  {
    s8 first;
    s8 bytes[7];
    s32 value;
  } data;
  u8 *p;
  long kind;
  s8 *bytes;
  u32 index;
  s32 base;
  s32 value;
  s32 result;
  char new_var3;
  M2C_UNK *callback;
  f32 timer;
  u8 new_var;
  int new_var2;
  p = *((u8 **) (arg0 + 0x30));
  FUN_002ebbd0(p);
  timer = (*((f32 *) (p + 0x54))) - D_004703BC;
  *((f32 *) (p + 0x54)) = timer;
  if (timer <= 0.0f)
  {
    FUN_0027daf0(*((s32 *) (p + 8)), &data);
    kind = FUN_0027dae0(*((void **) (p + 8)));
    bytes = data.bytes;
    *((s8 *) (p + 0x5F)) = data.first;
    *((s8 *) (p + 0x58)) = bytes[0];
    *((s8 *) (p + 0x59)) = bytes[1];
    *((s8 *) (p + 0x5A)) = bytes[2];
    *((s8 *) (p + 0x5B)) = bytes[3];
    *((s8 *) (p + 0x5C)) = bytes[4];
    *((s8 *) (p + 0x5D)) = bytes[5];
    *((s8 *) (p + 0x5E)) = bytes[6];
    *((s32 *) (p + 0x60)) = data.value;
    new_var2 = *((u8 *) (p + 0x5F));
    base = *((s32 *) (p + 0x60));
    index = new_var2;
    new_var = (u8) index;
    new_var3 = kind;
    if (((s32) new_var3) == 0x26)
    {
      result = 0;
    }
    else
    {
      value = D_00455760[new_var3][new_var];
      result = (value == 0) ? (0) : (value - base);
    }
    *((s32 *) (p + 0x64)) = result;
    FUN_002ebac0(p, index, base);
    callback = D_002EBFB0;
    if (D_002EBFB0 == ((void *) 0))
    {
      callback = (void *) 0;
    }
    *((M2C_UNK **) (arg0 + 0x1C)) = callback;
  }
}




