#include "m2c_prelude.h"
void FUN_00218f00(s32);
void cleanup_audio_routes(s32);
#include <stdint.h>
#include "tcb_scheduler.h"
#include "character_audio_resource_request.h"

extern s32 D_0044F494[];
extern u8 *D_00470570;
extern char D_0046A3B8[];
extern void FUN_002186d0();

void FUN_00219880(void)
{
  s32 index;
  u8 *record;
  u8 *base;
  u8 *start;
  s32 route;
  s16 selected;
  u8 *tcb;
  index = 2;
  base = D_00470570;
  start = base + 0x5c4;
  record = start + 0x40;
  do {
    route = *(s32 *)(record + 8);
    if (route >= 0 && route < 5) cleanup_audio_routes(route);
    route = *(s32 *)(record + 8);
    if (route != 0 && route != 1) *(s32 *)(record + 8) = -1;
    *(s32 *)(record + 0xc) = 0;
    *(s32 *)(record + 0x10) = 0;
    *(s16 *)(record + 0x14) = -1;
    *(s16 *)(record + 0x16) = -1;
    *(s32 *)(record + 0x18) = 0xbf800000;
    index++;
    record += 0x20;
  } while (index < 5);
  start += 0x40;
  index = 2;
  do {
    route = *(s32 *)(start + 0x1c);
    if (route != 0) {
      retire_tcb_record((tcb_record *)(uintptr_t)route);
      *(s32 *)(start + 0x1c) = 0;
    }
    index++;
    start += 0x20;
  } while (index < 5);
  selected = *(s16 *)(base + 0x7e6);
  if (selected < 0) {
    base = D_00470570;
    route = *(s32 *)(base + 0x684);
    if (route != -1) {
      CharacterAudioResourceRequestRecord *request;
      CharacterAudioFadeTaskContext *task;
      record = base + (route << 5);
      start = record + 0x5c4;
      request = (CharacterAudioResourceRequestRecord *)start;
      if (request->unknown_1c != 0u) {
        task = (CharacterAudioFadeTaskContext *)(uintptr_t)request->unknown_1c;
      } else {
        task = (CharacterAudioFadeTaskContext *)register_tcb((uintptr_t)FUN_002186d0, 0u, 0x4080u, 0x20u, 0x800002u, D_0046A3B8);
      }
      task->request_record_30 = request;
      tcb = (u8 *)task;
      *(f32 *)(tcb + 0x34) = *(f32 *)start;
      *(s32 *)(tcb + 0x38) = 0;
      *(s32 *)(tcb + 0x3c) = 0;
      *(s32 *)(tcb + 0x40) = 0x42f00000;
      *(u8 **)(start + 0x1c) = tcb;
      *(s32 *)(base + 0x684) = -1;
    }
  } else {
    FUN_00218f00(*(s32 *)(D_0044F494[0] + selected * 4));
  }
}
