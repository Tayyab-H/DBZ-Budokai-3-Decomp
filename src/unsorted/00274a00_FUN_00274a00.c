#include "m2c_prelude.h"
#include "progress_menu_task.h"
#include <stddef.h>

typedef struct {
  MenuTask menu;
  u8 padding_20[0x10];
  s32 transition_countdown;
} MenuTaskTransitionStorage;

typedef char MenuTaskTransitionSlotCheck[(offsetof(MenuTask, step) == 0x1C) ? 1 : -1];
typedef char MenuTaskTransitionCountCheck[(offsetof(MenuTaskTransitionStorage, transition_countdown) == 0x30) ? 1 : -1];

void FUN_0026d570(s32);
void FUN_00274120(void);
void FUN_00284090(s32);
void set_audio_route_state(s32, char);
extern u8 *D_00470808;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_00276470(u8 *);

typedef struct { s32 motion; u8 gap[4]; s32 elapsed; } MenuAnimationTrack;
static inline void start_menu_track(MenuAnimationTrack *track, s32 motion)
{
  track->motion = motion;
  track->elapsed = 0;
}

void FUN_00274a00(MenuTask *task)
{
  s32 *p30 = &((MenuTaskTransitionStorage *)task)->transition_countdown;
  (*((u32 *) (D_00470808 + 0x1D4)))++;
  (*((u32 *) (D_00470808 + 0x204)))++;
  (*((u32 *) (D_00470808 + 0x234)))++;
  (*((u32 *) (D_00470808 + 0x264)))++;
  (*((u32 *) (D_00470808 + 0x294)))++;
  (*((u32 *) (D_00470808 + 0x2C4)))++;
  (*((u32 *) (D_00470808 + 0x3B4)))++;
  FUN_00274120();
  if ((*D_00492FCE) | (*D_00493086))
  {
    set_audio_route_state(1, 1);
    FUN_00284090(0);
    *p30 = 0x3C;
    start_menu_track((MenuAnimationTrack *)(D_00470808 + 0x1CC), 1);
    start_menu_track((MenuAnimationTrack *)(D_00470808 + 0x22C), 0x17);
    {
      u8 *menu_state = D_00470808;
      *(s32 *)(menu_state + 0x1FC) = 0x14;
      *(s32 *)(menu_state + 0x204) = 0;
      *(s32 *)(menu_state + 0x20C) = -1;
    }
    start_menu_track((MenuAnimationTrack *)(D_00470808 + 0x3AC), 1);
    FUN_0026d570(0);
    /* Preserve the retail null-select shape; the linked step is nonnull. */
    task->step.raw = FUN_00276470 == 0 ? 0 : FUN_00276470;
  }
}
