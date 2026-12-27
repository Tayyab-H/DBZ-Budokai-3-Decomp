#include "common.h"
extern s32 D_004702A0;
extern s32 D_00470244;
extern s32 (*D_0047CAA0[])(u8 **,s32,s32);
extern u8 *D_0047CAA4[];
extern u8 *D_0047CAA8[];
extern u8 *D_0047CAAC[];
extern const u128 *D_003F0250[];
s32 append_cached_render_state_packet(u128 **cursor,s32 state_class,u32 flags)
{
    u8 *custom;
    s32 key,index;
    D_004702A0=0;
    D_0047CAA4[0]=0;
    if(flags&0x03C00000) {
      s32 (*handler)(u8 **,s32,s32)=D_0047CAA0[0];
      if(handler) {
        key=handler(&custom,state_class,flags);
        if(custom) {
            if(D_00470244==key) return 0;
            **cursor=*(u128 *)custom;
            D_00470244=key;
            ++*cursor;
            return 1;
        }
        if(key==-1) return -1;
      }
    }
    switch(state_class) {
    case 7:
        index=flags&7;
        if(flags&0x4000) index+=0x60;
        if(flags&0x80) index+=0x30;
        if(flags&0x40) index+=0x10;
        else if(flags&0x2000) index+=0x20;
        if(flags&8) index+=8;
        key=index+0x700;
        break;
    case 3:
        index=(s32)(flags&2)>>1;
        if(flags&0x80) index+=2;
        key=index+0x300;
        break;
    case 5:
        index=flags&7;
        if(flags&0x80) index+=8;
        key=index+0x500;
        break;
    case 1:
        index=(s32)(flags&2)>>1;
        if(flags&0x80) index+=2;
        key=index+0x100;
        break;
    default:
        for(;;) {}
    }
    if(D_00470244==key) return 0;
    **cursor=D_003F0250[state_class][index];
    D_00470244=key;
    ++*cursor;
    switch(flags&0x2008) {
    case 0x2008: D_0047CAA4[0]=D_0047CAAC[0]; break;
    case 0x2000: D_0047CAA4[0]=D_0047CAA8[0]; break;
    }
    return 1;
}
