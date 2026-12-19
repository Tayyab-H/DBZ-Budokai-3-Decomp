#include "m2c_prelude.h"

void begin_fade_decrement(s32, s32);
typedef struct Task Task;
typedef void (*Callback)(Task *);
Task *register_tcb(Callback, Callback, u32, u32, u32, const char *);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0610[4];
extern const char D_0046B460[];
extern void FUN_00269a00(Task *);
extern void FUN_0026d030(Task *);

typedef struct { u8 pad[0x1C]; Callback next_frame; u8 pad2[0x10]; s32 elapsed_frames; } IntroTask;

void FUN_0026d150(IntroTask *task)
{
  s32 *elapsed = &task->elapsed_frames;
  s32 frames = *elapsed;
  *elapsed = (s32)((u32)frames + 1u);
  if (!((((f32)frames) * D_004703BC) < 30.0f))
  {
    Task *next_task;
    *elapsed = 0;
    set_audio_route_gain(0, D_004E0610[0]);
    set_audio_route_state(0, 0);
    request_audio_resource_on_route(0, 0x210A6, 0);
    begin_fade_decrement(-1, 0);
    task->next_frame = FUN_0026d030 == 0 ? (Callback)0 : FUN_0026d030;
    next_task = register_tcb(FUN_00269a00, 0, 0x3000, 0x200, 1, D_0046B460);
    *(Task **)(D_004707E0 + 0x1C) = next_task;
  }
}
