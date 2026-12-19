#include "m2c_prelude.h"

void FUN_00144a40(int a, int b, float f);
void cleanup_audio_routes(int a);
void set_audio_route_gain(int a, float f);
typedef struct { char pad[0x34]; f32 a; f32 b; f32 c; } S;
extern char D_004E05DC[];

void FUN_00305ad0(void)
{
  S *p; p = (S *)D_004E05DC; p = (S *)((char *)p);
  FUN_00144a40(-1, 0, p->b);
  set_audio_route_gain(0, p->a);
  set_audio_route_gain(1, p->c);
  set_audio_route_gain(2, p->c);
  set_audio_route_gain(3, p->c);
  cleanup_audio_routes(0);
  cleanup_audio_routes(1);
  cleanup_audio_routes(2);
  cleanup_audio_routes(3);
}
