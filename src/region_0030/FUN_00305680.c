#include "m2c_prelude.h"
typedef struct { f32 element[4]; } Quad;
enum { X, Y, Z, W };
typedef struct {
    u8 leading[0x10];s32 count; s32 item[3];s32 selected;
    u8 gap[0x13c]; s32 atlas_address;
} Options;
typedef char OptionsSize[(sizeof(Options) == 0x164) ? 1 : -1];
extern u8 *D_0047097C;
/* The file-work initializer stores the atlas address as a 32-bit word. */
/* The same x/z/w are supplied for all three centred stack positions. */
static inline void set_origin(Quad *p,f32 y) {
    p->element[X]=320.0f; p->element[Y]=y; p->element[Z]=0.0f; p->element[W]=1.0f;
}
extern void FUN_00305130(const f32 *, f32 *, u8 *, s32, s32);
void FUN_00305680(void) {
    /* 00306140 appends 0..2 optional rows and exactly one fixed row. */
    Options *options=(Options *)D_0047097C;
    Quad pos,color;
    s32 row;
    switch(options->count) {
    case 1:
        set_origin(&pos,360.0f); break;
    case 2:
        set_origin(&pos,342.5f); break;
    case 3:
        set_origin(&pos,325.0f); break;
    }
    row=0;
    if(row<options->count) {
        const u8 *row_cursor=(const u8 *)options;
        s32 texture=0x700000;
        f32 *g=&color.element[Y],*b=&color.element[Z],*a=&color.element[W],*y=&pos.element[Y];
        do {
            if(*(const s32 *)(row_cursor+0x14)!=-1) {
                if(row!=options->selected) {
                    color.element[X]=0.5f; *g=0.5f; *b=0.5f; *a=1.0f;
                } else {
                    color.element[X]=1.0f; *g=1.0f; *b=1.0f; *a=1.0f;
                }
                FUN_00305130(pos.element,color.element,(u8 *)(u32)options->atlas_address,*(const s32 *)(row_cursor+0x14),texture);
                *y+=35.0f;
            }
            row_cursor+=sizeof(options->item[0]); ++row; texture+=0x500;
        } while(row<options->count);
    }
}
