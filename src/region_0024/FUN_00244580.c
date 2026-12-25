#include "m2c_prelude.h"

typedef struct {
    char pad0[0x50];
    s16 a0, a2, a4, a6, a8, aa, ac;
    char pad1[0xe];
    s32 bc;
    char pad2[8];
    s32 c8;
    char pad3[0x18];
    s16 e4, e6;
    char pad4[8];
    s16 f0, f2;
    char pad5[0xc];
} Message;

void *memset_001258f8(void *, s32, u32);
void prepare_shot_resource_message(void *);
void dispatch_character_shot_resource_operation(s32, void *);

void FUN_00244580(s32 arg0, s32 arg1, s32 arg2)
{
  Message msg;
  s16 *op;
  memset_001258f8(&msg, 0, sizeof(msg));
  msg.a0 = 0x800;
  if (arg2 == 6)
  {
    op = &msg.a2;
    *op = 3;
  }
  else
  {
    op = &msg.a2;
    *op = 2;
  }
  msg.a6 = 0;
  msg.a8 = 0;
  msg.f2 = arg2;
  msg.a4 = 11;
  msg.e4 = 1;
  msg.f0 = 2;
  msg.aa = 198 - arg2;
  msg.e6 = 1;
  msg.bc = arg0;
  msg.ac = 198;
  msg.c8 = arg1;
  prepare_shot_resource_message(&msg);
  dispatch_character_shot_resource_operation(*op, &msg);
}


