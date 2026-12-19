#include "m2c_prelude.h"
/* First 0x16 bytes of the selection state allocated by 0030D480. */
typedef struct {
    u8 prefix[0xA];
    s8 controller_mask, side;
    u8 gap[4];
    s16 count, selection, top;
} MenuList;
extern u16 D_00492FD2[], D_00493032[], D_0049308A[], D_004930EA[];
extern s16 D_005C412E[], D_005C4132[];
extern f32 D_004E0614[];
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern void FUN_0030c280(u8 *);
extern void FUN_0030bd30(void *);
void FUN_0030c400(MenuList *m) {
    s16 previous=m->selection;
    s8 mask=m->controller_mask;
    u16 buttons=0;
    if(mask&1) buttons |= (u16)(*D_00492FD2 | *D_00493032);
    if(mask&4) buttons |= (u16)(*D_0049308A | *D_004930EA);
    if(buttons&0x10) {
        if(previous!=0) {
            --m->selection;
            if(m->selection==0) m->top=0;
            else if(m->selection<m->top+1) m->top=m->selection-1;
        }
    } else if(buttons&0x40) {
        if(previous<m->count-1) {
            ++m->selection;
            if(m->selection>=m->count-1) {
                m->top=m->count-8;
                if(m->top<0) m->top=0;
            } else if(m->selection-m->top>6) m->top=m->selection-6;
        }
    } else if(buttons&0x80) {
        if(m->top<9) m->top=0; else m->top-=8;
        m->selection=m->top;
    } else if(buttons&0x20) {
        if(m->top<=m->count-17) {
            m->top+=8; m->selection=m->top;
        } else if(m->top<=m->count-9) {
            m->top=m->count-8; m->selection=m->top;
        }
    }
    if(m->selection>=m->count) m->selection=m->count-1;
    if(m->selection<0) m->selection=0;
    if(m->count-1<m->top) m->top=m->count-1;
    if(m->top<0) m->top=0;
    D_005C412E[m->side]=m->top;
    D_005C4132[m->side]=m->selection;
    if(previous!=m->selection) {
        FUN_00143f20(0,0,*D_004E0614);
        if(!(*D_004E0614<=0.0f)) FUN_00143d60(0,0,2,0);
        FUN_0030c280((u8 *)m);
        FUN_0030bd30(m);
    }
}
