#include "m2c_prelude.h"
s32 FUN_00143d60(s32,s32,s32,s32 *);
s32 FUN_00143f20(s32,s32,f32);
void FUN_0027d330(void *,s64);
s8 FUN_0027daa0(void *);
s8 FUN_0027dab0(void *);
void FUN_0027ea60(u8 *);
void FUN_0027f070(u8 *);
void FUN_0027f290(u8 *);
void FUN_0027f4a0(u8 *);
void FUN_0027f680(u8 *);
extern f32 D_004703BC;
extern s32 D_00470838[2];
extern s64 D_004B4B48[];
extern f32 D_004E0614[];
extern u8 D_0058F680[];
extern void FUN_0027fe10(u8 *);

typedef struct Obj { u8 *slots[2]; u8 pad[0x35]; s8 mode; u8 pad2[2]; f32 timer; f32 value; } Obj;
void FUN_0027feb0(u8 *arg0)
{
  s8 *state;
  Obj *obj;
  s32 j;
  s32 k;
  s32 ready_index;
  u8 **q;
  u8 **r;
  s32 *flags;
  u8 *data;
  f32 value;
  f32 updated;
  void (*callback)(u8 *);
  state = (s8 *) (arg0 + 0x30);
  obj = *((Obj **) (arg0 + 0x38));
  FUN_0027ea60((u8 *)obj);
  j = 0;
  flags = D_00470838;
  data = D_0058F680;
  do
  {
    if (((*flags) & 0x7fff) == 4)
    {
      *D_004B4B48 |= *((s64 *) (data + 0x90));
    }
    j++;
    data += 0xD680;
    flags++;
  }
  while (j < 2);
  { s32 apply_index; u8 **p;
    apply_index=0; p=obj->slots;
    do { FUN_0027d330(*p,*D_004B4B48); apply_index++; p++; } while(apply_index<2);
  }
  value = obj->value;
  if (value < 40.0f)
  {
    updated = value + D_004703BC;
    obj->value = updated;
    if (!(updated < 40.0f))
    {
      FUN_00143f20(1, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(1, 0, 10, 0);
      }
    }
  }
  ready_index = 0;
  q = obj->slots;
  do
  {
    if ((s64)FUN_0027dab0(*q) <= (4 - 1))
    {
      return;
    }
    ready_index++;
    q++;
  }
  while (ready_index < 2);
  switch (state[5])
  {
    case 0:
      FUN_0027f680(arg0);
      break;

    case 1:
      FUN_0027f4a0(arg0);
      break;

    case 2:
      FUN_0027f290(arg0);
      break;

    case 3:
      FUN_0027f070(arg0);
      break;

  }

  k = 0;
  r = obj->slots;
  do
  {
    if ((s64)FUN_0027daa0(*r) != 1)
    {
      return;
    }
    k++;
    r++;
  }
  while (k < 2);
  obj->timer = 30.0f;
  obj->mode = 3;
  if (FUN_0027fe10 == 0) callback=0; else callback=FUN_0027fe10;
  *(void (**)(u8 *))(arg0+0x1c) = callback;
}




