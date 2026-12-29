#include "m2c_prelude.h"
typedef union {u128 align;u32 words[4];} Vector;
typedef struct {u8 pad0[0x10];Vector pos;u8 pad20[0x30];s16 flags,selector,w54;u8 pad56[0x16];u8 *actor;u8 pad70[0x24];s16 w94,w96,w98;u8 pad9A[6];s16 wA0,wA2,wA4;u8 padA6[0xA];} Shot;
typedef struct {Vector pos;u8 *actor;s16 group,command;u8 pad18[8];} ModeCommand;
extern const s8 D_00451CC0[][12];
extern void FUN_0020f700(s32);
extern void *memset_001258f8(void *,s32,u32);
extern void prepare_shot_resource_message(void *),dispatch_character_shot_resource_operation(s32,void *),FUN_0025bd40(ModeCommand *);
void FUN_00245a80(u8 *actor, s32 variant)
{
  struct 
  {
    ModeCommand command;
    Shot shot;
  } frame;
  s32 condition = *((s32 *) (actor + 0x1CFC));
  Vector *command_pos;
  const s8 *row;
  if (condition == 0x23)
  {
    row = D_00451CC0[*((s32 *) (actor + 0xB9C))] + (variant * 4);
  }
  else
  {
    row = D_00451CC0[condition] + (variant * 4);
  }
  FUN_0020f700(-1);
  memset_001258f8(&frame.shot, 0, 0xB0);
  frame.shot.flags = 0x400;
  frame.shot.selector = 0;
  frame.shot.w54 = 0;
  frame.shot.pos.words[1] = 0xC59C4000;
  frame.shot.pos.words[0] = 0x3F800000;
  frame.shot.pos.words[2] = 0x3F800000;
  frame.shot.w94 = 3;
  frame.shot.w98 = 3;
  frame.shot.pos.words[3] = 0x3F800000;
  frame.shot.w96 = 1;
  frame.shot.wA0 = row[0];
  frame.shot.wA2 = row[1];
  frame.shot.wA4 = row[2];
  frame.shot.actor = actor;
  prepare_shot_resource_message(&frame.shot);
  dispatch_character_shot_resource_operation(frame.shot.selector, &frame.shot);
  if (row[3] != (-1))
  {
    memset_001258f8(&frame.command, 0, 0x20);
    command_pos = &frame.command.pos;
    {
      Vector *src = &frame.shot.pos;
      Vector *dst = command_pos;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(src)
sqc2 vf1,0(dst)
}
    }
    frame.command.actor = actor;
    frame.command.group = 1;
    frame.command.command = (s8) row[3];
    FUN_0025bd40(&frame.command);
  }
}



