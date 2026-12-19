#include "m2c_prelude.h"

void advance_render_animation_node(s32, float);
void set_resource_translation_context(s32, s32);
typedef struct { s32 a, b, c, d; } E16;
extern E16 *D_004573C0[];
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_005C9F14[];
extern s32 D_005C9F1C[];
extern s32 D_005C9F60[];
extern s32 D_005C9F64[];
extern s32 D_005C9F68[];
extern s32 D_005C9F6C[];
#define D_005C9F14 (*D_005C9F14)
#define D_005C9F1C (*D_005C9F1C)
#define D_005C9F60 (*D_005C9F60)
#define D_005C9F64 (*D_005C9F64)
#define D_005C9F68 (*D_005C9F68)
#define D_005C9F6C (*D_005C9F6C)

void FUN_002e9600(void)
{
  u8 *temp_s2;
  s32 var_s1;
  s32 var_s0;
  s32 t;
  temp_s2 = D_0046FDFC;
  var_s1 = 0;
  if (*(s32 *)(D_00470570 + 0x88EC) != 0) return;
  if (D_005C9F14 == 0) return;
  if (D_005C9F1C != 0 && D_005C9F68 != 0) {
    t = *(s32 *)(temp_s2 + 0xE64);
    D_00470704 = t;
    D_0047070C = 0x04001000;
    D_00470708 = 0;
    set_resource_translation_context(t, 0x04001000);
    D_00470238 = 0;
    advance_render_animation_node(D_005C9F68, 1.0f);
  }
  if (D_005C9F6C != 0) {
    switch (D_004573C0[D_005C9F60][D_005C9F64].a) {
    case 0:
      var_s1 = *(s32 *)(temp_s2 + 0xE60);
      var_s0 = 0x04000000;
      break;
    case 1:
      var_s1 = *(s32 *)(temp_s2 + 0xE84);
      var_s0 = 0x04010000;
      break;
    case 2:
      var_s1 = *(s32 *)(temp_s2 + 0xE64);
      var_s0 = 0x04001000;
      break;
    }
    D_00470704 = var_s1;
    D_00470708 = 0;
    D_0047070C = var_s0;
    set_resource_translation_context(var_s1, var_s0);
    D_00470238 = 0;
    advance_render_animation_node(D_005C9F6C, 1.0f);
  }
}
