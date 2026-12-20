/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_acsr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_CHARACTER_H
#define BATTLE_CHARACTER_H
typedef struct Mtx {
    f32 m[4][4];
} __attribute__((aligned(16))) Mtx;
typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;
#endif
typedef struct AcsrOwner {
      s32 unk000;
      s32 unk004;
      u8 unk008[0x408 - 0x008];
      Mtx *matrices;
} AcsrOwner;
typedef struct AcsrData {
      u8 unk00[0x10];
      s32 file;
} AcsrData;
typedef struct AcsrFile {
      s32 unk00;
      s16 state;
      u8 unk06[0x40 - 0x06];
      struct AcsrFile *next;
      u8 unk44[0x50 - 0x44];
      s32 data;
} AcsrFile;
typedef struct Acsr {
      s32 model;
      s32 unk04[2];
      AcsrData *data;
      AcsrOwner *owner;
      s32 joint;
      s32 unk18;
      void *unk1C;
      s32 unk20;
      s32 unk24;
      AcsrFile *file;
      AcsrFile *loading;
} Acsr;
extern void set_resource_translation_context(s32, void *);
extern void func_0013B0B0(void *);
extern void func_0013B110(s32);
extern void func_0013B960(Mtx *);
extern void func_0013E0A0(s32);
static inline void Acsr_Draw(Acsr *a) {
    set_resource_translation_context(a->unk18, a->unk1C);
    func_0013B0B0(0);
    if (a->owner != 0) {
        func_0013B960(&a->owner->matrices[a->joint]);
    }
    func_0013E0A0(a->model);
    func_0013B110(1);
}
extern s32 func_0029D8D0(void);
extern Vec4 *func_0029D4A0(void);
extern void func_00133D90(f32);
extern void func_00133D80(u32);
extern void update_render_state_words(s32, s32, s32, s32, s32);
void draw_character_model_component_with_global_color_override(Acsr *a) {
    Vec4 *c;
    if (a != 0 && !(func_0029D8D0() & 2)) {
        Acsr_Draw(a);
    }
    if (a != 0 && (func_0029D8D0() & 2)) {
        c = func_0029D4A0();
        func_00133D90(c->w);
        func_00133D80(((u32)(255.0f * c->z) << 16) | ((u32)(255.0f * c->y) << 8) | (u32)(255.0f * c->x));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
        Acsr_Draw(a);
        update_render_state_words(0, 0x8000, 0, 0, 0);
        func_00133D90(0.0f);
    }
}
