#include "m2c_prelude.h"
extern u32 advance_pseudorandom_state(s32);
extern s32 passes_character_render_state_gate(void *);
extern u8 D_0058BBB0[];
s32 roll_linked_character_animation_gate(u8 *actor)
{
    u8 *table,*other,*entry,*state,*action,*temp; s32 *flags; s32 result,level,scale,index,base,chance;
    flags=0; result=0; state=0; action=0;
    table=D_0058BBB0;
    index=*(s32 *)(actor+0x1350);
    scale=256;
    other=*(u8 **)(actor+0x1354);
    entry=table+index*192;
    level=*(s8 *)(entry+0xb5);
    base=*(u16 *)(*(u8 **)(entry+8)+0x128);
    chance=!passes_character_render_state_gate(actor) || *(s16 *)(entry+0x1c)!=1;
    temp=*(u8 **)(other+0x17a0);
    if(temp) { state=other+0x1360; action=temp; flags=(s32 *)(action+0x20); }
    if(action) {
        s32 bits=*flags;
        if(bits&0x100) chance=1;
        if(bits&0x40) {
            if(level!=0) scale<<=2;
            else scale=0x180;
        } else if(*(s16 *)(action+0xe)<=0) scale=0x180;
        else if(*(s32 *)(state+0x1ec)==*(s32 *)(*(u8 **)(state+0x1e4)+8)) scale>>=1;
    }
    if(chance) scale=(s32)((u32)scale<<(level+1));
    else if(*(s16 *)(entry+0x1c)==1) {
        f32 value;
        if((*(f32 *)(actor+0x1a40) > 0.0f)) value=*(f32 *)(actor+0x17d4);
        else value=*(f32 *)(actor+0x17d0);
        if(value<1000.0f) scale=0;
        if(value<2000.0f) scale>>=4;
    }
    if(*(s16 *)(entry+0xbe)>0) scale>>=2;
    scale=(((s32)(base*scale)>>8)*100)>>8;
    if((advance_pseudorandom_state(0x20)/10u)%100u < (u32)scale) result=1;
    return result;
}
