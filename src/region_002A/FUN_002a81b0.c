#include "m2c_prelude.h"
extern u8 D_004700B4[4],D_004700B8[4];
extern u8 D_004E6560[];
extern s8 D_00511450[];
typedef struct {u8 pad[0x11dc];s32 mode;} State;
void FUN_002a81b0(s32 value) {
    s32 bank=D_00511450[0];
    s32 type=(u32)(value&0xffff0000u)>>16;
    s32 key=value&0xffff;
    State *state=(State *)(D_004E6560+bank*0x1210+0x80);
    if(type==0x6a) goto accepted_type;
    if(type==0x68) goto accepted_type;
    if(type==0x66) goto accepted_type;
    switch(type) {case 0x64:goto accepted_type;default:return;}
accepted_type:
    if(key==34) goto mode5;
    if(key==17) goto mode4;
    if(key==7) goto alternate;
    if(key==13) goto common;
    if(key==12) goto common;
    if(key==11) goto common;
    if(key==10) goto common;
    if(key==4) goto common;
    if(key==3) goto common;
    if(key==2) goto common;
    switch(key) {case 0:goto common;default:goto mode0;}
common:
    state->mode=D_004700B4[(type-0x64)/2];return;
alternate:
    state->mode=D_004700B8[(type-0x64)/2];return;
mode4:
    state->mode=4;return;
mode5:
    state->mode=5;return;
mode0:
    state->mode=0;
}


