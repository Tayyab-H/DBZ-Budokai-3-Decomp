#include "m2c_prelude.h"

typedef struct {
    u8 pad00[0x20];
    const f32 *point;
    f32 ratio, intensity;
    u32 flags;
    u8 pad30[0xA];
    s8 preset;
    u8 pad3b[0x45];
} ActorAura;
typedef char ActorAuraSize[(sizeof(ActorAura) == 0x80) ? 1 : -1];

typedef struct AuraRender AuraRender;
struct AuraRender {
    u8 pad00[0x24];
    AuraRender *parameters;
    u8 pad28[0x2C];
    f32 scale;
    u8 pad58[4];
    f32 field5c, field60;
};

typedef struct { f32 value[14]; } AuraCoefficients;
typedef struct { u8 pad[0x264]; const f32 *point; } SceneView;
extern u8 *D_0046FE44;
extern SceneView *D_00470570;
extern void *FUN_00240f40(u32, s32);
extern void *FUN_00240ef0(s32);
extern void FUN_00241710(s32);
extern f32 distance_between_xyz_points(const f32 *, const f32 *);
void FUN_002433f0(s32 chr)
{
    ActorAura *character = (ActorAura *)(D_0046FE44 + (u32)chr * sizeof(ActorAura));
    AuraRender *front = FUN_00240f40(chr, 0);
    AuraRender *back = FUN_00240f40(chr, 1);
    AuraRender *front_child = front->parameters;
    AuraRender *back_child = back->parameters;
    const AuraCoefficients *coeff = FUN_00240ef0(character->preset);
    f32 distance, intensity;
    FUN_00241710(chr);
    intensity = character->ratio;
    if (!(intensity <= 0.0f)) {
        front->field60 = coeff->value[0] + coeff->value[1] * intensity;
        back->field60 = coeff->value[7] + coeff->value[8] * character->ratio;
    } else {

        front->field60 = 0.0f;
        back->field60 = 0.0f;
    }
    if (character->flags & 2) {
        front->scale = 4.0f;
        front->field5c = coeff->value[3];
        front->field60 = coeff->value[4];
        front_child->field60 = coeff->value[5];
        back->scale = 4.0f;
        back->field5c = coeff->value[10];
        back->field60 = coeff->value[11];
        back_child->field60 = coeff->value[12];
    } else if (character->flags & 0x10) {
        front->scale = -3.0f;
        front->field5c = coeff->value[3];
        front->field60 = coeff->value[4];
        front_child->field60 = coeff->value[5];
        back->scale = -3.0f;
        back->field5c = coeff->value[10];
        back->field60 = coeff->value[11];
        back_child->field60 = coeff->value[12];
    } else {
        front->scale = -3.0f;
        front->field5c = coeff->value[2];
        front_child->field60 = coeff->value[6];
        back->scale = -3.0f;
        back->field5c = coeff->value[9];
        back_child->field60 = coeff->value[13];
    }
    distance = distance_between_xyz_points(D_00470570->point, character->point);
    if (distance < 30.0f) {
        f32 falloff = 1.0f - (30.0f - distance) / 30.0f;
        falloff *= falloff;
        front->field60 *= falloff;
        back->field60 *= falloff;
        character->intensity *= falloff;
    }
}
