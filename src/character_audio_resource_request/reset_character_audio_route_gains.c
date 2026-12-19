#include "m2c_prelude.h"

void set_audio_route_gain(s32, float);
extern s32 D_00470570;
extern float D_004E0610[];
extern float D_004E0614[];
extern float D_004E0618[];

void reset_character_audio_route_gains(s32 arg0)
{
  s32 base = D_00470570 + 0x5C4;
  s32 var_a2 = (arg0) ? (0) : (2);
  s32 *var_a1;
  float temp_f22 = D_004E0610[0];
  float temp_f21 = D_004E0614[0];
  float temp_f20 = D_004E0618[0];
  if (var_a2 < 5)
  {
    var_a1 = (s32 *) (base + (var_a2 << 5));
    do
    {
      var_a2++;
      *var_a1 = 0x3F800000;
      var_a1 += 8;
    }
    while (var_a2 < 5);
  }
  if (arg0 != 0)
  {
    set_audio_route_gain(0, temp_f22);
    set_audio_route_gain(1, temp_f22);
  }
  set_audio_route_gain(3, temp_f20);
  set_audio_route_gain(4, temp_f20);
  set_audio_route_gain(2, temp_f21);
}

