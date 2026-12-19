#include "m2c_prelude.h"

s32 FUN_00143870(u8 *);
s32 FUN_00143b50(s32, s32);
extern s32 D_00470328;
extern s8 *D_005AA59C[];
extern void FUN_002980f0(void *);
typedef void (*TaskCallback)(void *);

void FUN_00298420(void *arg0)
{
  s8 *audio_state;
  struct {
    s32 slot;
    s32 allocation_size;
    s32 argument;
    u8 reserved_reply[4];
  } packet;
  s8 *task_bytes;
  TaskCallback callback;
  if (D_00470328 == 0)
  {
    FUN_00143b50(0xA, 1);
    packet.slot = 1;
    audio_state = D_005AA59C[0];
    task_bytes = (s8 *)arg0;
    packet.allocation_size = *((s32 *) (audio_state + 0x44));
    packet.argument = *((s32 *) (audio_state + 0x50));
    /* RPC operation 4 ignores input word 3 and writes the reply there. */
    FUN_00143870((u8 *)&packet);
    callback = FUN_002980f0;
    *(TaskCallback *)(task_bytes + 0x1C) = callback == 0 ? 0 : callback;
  }
}
