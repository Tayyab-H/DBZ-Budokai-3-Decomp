/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_1D5B30.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Fighter {
    char pad0[0x6];
    s8 f6;
    char pad7[0x29];
    s32 f30;
    f32 f34;
    f32 f38;
    s32 f3C;
    char pad40[0x500];
    void * f540;
    char pad544[0x4];
    s32 f548;
    char pad54C[0x1C];
    s32 f568;
    char pad56C[0xD4];
    s32 f640;
    s32 f644;
    s32 f648;
    char pad64C[0x20];
    s8 f66C;
    char pad66D[0x45C];
    s8 fAC9;
    char padACA[0x3];
    s8 fACD;
    char padACE[0xA2];
    s32 fB70;
    void * fB74;
    char padB78[0x10];
    void *fB88;
    void *fB8C;
    char padB90[0xC];
    s32 fB9C;
    char padBA0[0x4];
    s32 fBA4;
    s32 fBA8;
    char padBAC[0xAC];
    f32 fC58;
    char padC5C[0x40];
    s32 fC9C;
    char padCA0[0xC];
    s16 fCAC;
    s16 fCAE;
    char padCB0[0x2];
    u16 fCB2;
    s16 fCB4;
    s16 fCB6;
    f32 fCB8;
    char padCBC[0x1];
    s8 fCBD;
    char padCBE[0x692];
    s32 f1350;
    struct Fighter *f1354;
    struct Fighter *f1358;
    char pad135C[0x48];
    s16 f13A4;
    char pad13A6[0x126];
    s32 f14CC;
    char pad14D0[0x28C];
    s32 f175C;
    char pad1760[0x20];
    f32 f1780;
    f32 f1784;
    f32 f1788;
    char pad178C[0x18];
    s32 f17A4;
    s32 f17A8;
    s32 f17AC;
    s32 f17B0;
    s32 f17B4;
    s32 f17B8;
    char pad17BC[0x14];
    f32 f17D0;
    f32 f17D4;
    char pad17D8[0x8];
    s32 f17E0;
    f32 f17E4;
    char pad17E8[0x4];
    s32 f17EC;
    char pad17F0[0x4];
    s32 f17F4;
    char pad17F8[0x47];
    s8 f183F;
    s32 f1840;
    char pad1844[0x4];
    f32 f1848;
    s32 f184C;
    char pad1850[0xC];
    f32 f185C;
    s32 f1860;
    s32 f1864;
    char pad1868[0x4];
    s32 f186C;
    char pad1870[0x38];
    s32 f18A8;
    char pad18AC[0x14];
    s32 f18C0;
    char pad18C4[0x18];
    s32 f18DC;
    s32 f18E0;
    char pad18E4[0x80];
    u8 f1964;
    u8 f1965;
    s16 f1966[0x40];
    u8 f19E6;
    u8 f19E7;
    char pad19E8[0x48];
    s16 f1A30;
    s16 f1A32;
    char pad1A34[0x6];
    s16 f1A3A;
    s16 f1A3C;
    char pad1A3E[0x2];
    f32 f1A40;
    char pad1A44[0x4];
    s32 f1A48;
    s32 f1A4C;
    f32 f1A50;
    f32 f1A54;
    s16 f1A58;
    char pad1A5A[0x16];
    s32 f1A70;
    s32 f1A74;
    s32 f1A78;
    s32 f1A7C;
    s32 f1A80;
    char pad1A84[0xC];
    s32 f1A90;
    s32 f1A94;
    char pad1A98[0x8];
    s32 f1AA0;
    s32 f1AA4;
    s32 f1AA8;
    s32 f1AAC;
    s32 f1AB0;
    s32 f1AB4;
    s16 f1AB8;
    char pad1ABA[0xE];
    void *f1AC8;
    char pad1ACC[0x2];
    s16 f1ACE;
    s16 f1AD0;
    s16 f1AD2;
    s16 f1AD4;
    s16 f1AD6;
    s32 f1AD8;
    s32 f1ADC;
    char pad1AE0[0x210];
    s32 f1CF0;
    s32 f1CF4;
    void *f1CF8;
    s32 f1CFC;
    char pad1D00[0x2C3];
    s8 f1FC3;
    char pad1FC4[0x4];
    s8 f1FC8;
    char pad1FC9[0x2];
    s8 f1FCB;
    char pad1FCC[0x1A];
    s16 f1FE6;
    s16 f1FE8;
    char pad1FEA[0x2];
    s16 f1FEC;
    s16 f1FEE;
    s16 f1FF0;
    char pad1FF2[0x6];
    s8 f1FF8;
    s8 f1FF9;
    char pad1FFA[0x5];
    u8 f1FFF;
    u8 f2000;
    s8 f2001;
    s8 f2002;
    s8 f2003;
    s8 f2004;
    char pad2005[0x8];
    s8 f200D;
    char pad200E[0x1];
    s8 f200F;
    s8 f2010;
    s8 f2011;
    s8 f2012;
    s8 f2013;
    char pad2014[0x1];
    s8 f2015;
    s8 f2016;
} Fighter;
typedef struct Slot {
    s32 a;
    s32 b;
} Slot;
typedef struct Game {
    char pad0[0x268];
    Slot f268[5];
    char pad290[0x330];
    s32 f5C0;
    char pad5C4[0x21E];
    s16 f7E2;
    char pad7E4[0x80F4];
    s32 f88D8;
    char pad88DC[0x10];
    s32 f88EC;
    f32 f88F0;
    char pad88F4[0x4];
    s32 f88F8;
    char pad88FC[0x20];
    s32 f891C;
    char pad8920[0x8];
    s32 f8928;
    char pad892C[0x18];
    s16 f8944;
    char pad8946[0x4];
    s16 f894A;
    char pad894C[0x2B];
    s8 f8977;
    char pad8978[0x1];
    s8 f8979;
    char pad897A[0x4];
    s16 f897E;
    char pad8980[0x128];
    s32 f8AA8;
    char pad8AAC[0x1];
    s8 f8AAD;
    char pad8AAE[0x4];
    s8 f8AB2;
    s8 f8AB3;
    char pad8AB4[0xEC3];
    s8 f9977;
} Game;
extern Game *D_00470570;
extern s32 func_00144430(void *);
extern void reset_character_audio_resource_request_state(void *);
void func_001E73C0(Fighter *c);
extern char D_00447450[];
extern void func_002194C0(void *, s32, s32, s32);
extern void advance_character_audio_resource_transition(void *);
extern void begin_character_audio_resource_transition(void *, s32, s32, s32);
void dispatch_character_animation_resource_event(Fighter *c, s32 a1) {
    s32 s1;
    char *s0;
    char *e;
    char *base;
    s32 k;
    s32 *p;

    s0 = (char *)D_00470570 + ((c->f1350 + 3) << 5) + 0x5C4;
    s1 = c->fB9C;
    k = c->fBA8;
    if (c->fBA4 != k) {
        base = c->f1CF8;
        if (*(u16 *)((char *)c + 0x1DB4) & (1 << k)) {
            e = (char *)c + 0x1D14 + k * 20;
        } else {
            e = base + 0xD4 + k * 20;
        }
        s1 = *(s16 *)((char *)D_00447450 + *(s16 *)(e + 2) * 96 + *(s16 *)(e + 4) * 8);
    }
    if (a1 >= 0x7D0) {
        func_002194C0(s0, s1, a1 - 0x7D0, -1);
    } else if (a1 >= 0x3E8) {
        p = (s32 *)((char *)c + 0x1A70);
        if (*p >= 0) {
            func_00144430(p);
            *p = -1;
        }
        func_001E73C0((Fighter *)((char *)c + 0x650));
        advance_character_audio_resource_transition(s0);
    } else {
        reset_character_audio_resource_request_state(s0);
        p = (s32 *)((char *)c + 0x1A70);
        if (*p >= 0) {
            func_00144430(p);
            *p = -1;
        }
        func_001E73C0((Fighter *)((char *)c + 0x650));
        begin_character_audio_resource_transition(s0, s1, a1, -1);
    }
}
