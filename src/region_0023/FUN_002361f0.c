#include "m2c_prelude.h"
extern u8 *D_00470570;
extern u8 D_0058BBB0[];
typedef struct { u8 prefix[0x14]; u8 *relocated_entries[19]; } SceneResourceBlob;

extern s32 lookup_animation_hyper_mode_mask(void);
extern s32 evaluate_character_resource_selector(u8 *,s32);
extern void process_resource_tree_character_fields(u8 *,u8 *);
#define B(p,o) (*(s8 *)((p)+(o)))
#define U(p,o) (*(u8 *)((p)+(o)))
#define H(p,o) (*(s16 *)((p)+(o)))
#define W(p,o) (*(s32 *)((p)+(o)))
#define P(p,o) (*(u8 **)((p)+(o)))
#define F(p,o) (*(f32 *)((p)+(o)))
void FUN_002361f0(void)
{
    u8 *scene=D_00470570;
    u8 *actor;
    s32 i=0;
    s32 offset;
    u8 *row;
    if(0<W(scene,0x88d8)) {
        row=D_0058BBB0;
        offset=0;
        do {
            u8 *desc;
            actor=D_00470570+offset+0x830;
            switch(H(D_00470570,0x7e2)) {
            case 0:
                B(row,0x16)=((const SceneResourceBlob *)P(row,4))->relocated_entries[B(scene,0x8ab5)][H(P(actor,0x1cf4),0x1c)];
                break;
            case 5:
                B(row,0x16)=H(P(actor,0x1cf4),0x1c);
                break;
            case 3:
                B(row,0x16)=((const SceneResourceBlob *)P(row,4))->relocated_entries[16][B(scene,0x8ab5)];
                break;
            case 4:
                {
                    s32 mask=lookup_animation_hyper_mode_mask();
                    B(row,0x16)=4;
                    if(mask&0x5000) B(row,0x16)=((const SceneResourceBlob *)P(row,4))->relocated_entries[17][0];
                    if(mask&0x2000) B(row,0x16)=((const SceneResourceBlob *)P(row,4))->relocated_entries[17][1];
                    if(mask&0x10000) B(row,0x16)=((const SceneResourceBlob *)P(row,4))->relocated_entries[17][2];
                    if(mask&0x8000) B(row,0x16)=((const SceneResourceBlob *)P(row,4))->relocated_entries[17][3];
                }
                break;
            }
            B(row,0x17)=B(row,0x16);
            W(row,0x18)=0;
            B(row,0x15)=W(actor,0xb9c);
            P(row,8)=((u8 **)P(P(row,4),0x10))[B(row,0x17)];
            P(row,0xc)=((u8 **)P(P(row,4),8))[B(row,0x15)];
            P(row,0x10)=P(((u8 **)P(P(row,4),8))[B(row,0x14)],0xc);
            desc=P(row,8);
            H(row,0x1c)=-1;
            W(row,0x28)=0;
            H(row,0x22)=U(desc,0x11e);
            H(row,0x24)=U(desc,0x125);
            H(row,0x26)=U(desc,0x126);
            B(row,0x35)=0;
            B(row,0x36)=0;
            B(row,0x37)=0;
            W(row,0x50)=0;
            H(row,0x58)=0;
            H(row,0x5c)=0;
            W(row,0x54)=0;
            H(row,0x3a)=-1;
            B(row,0x39)=0;
            H(row,0x3c)=0;
            H(row,0x3e)=-1;
            B(row,0x42)=-1;
            H(row,0x5e)=0;
            H(row,0x60)=0;
            B(row,0xa2)=0;
            B(row,0xa3)=0;
            B(row,0xa4)=0;
            H(row,0xa6)=0;
            H(row,0xa8)=0;
            B(row,0xaa)=0;
            B(row,0xab)=0;
            F(row,0xac)=-1.0f;
            F(row,0xb0)=-1.0f;
            B(row,0xb8)=0;
            B(row,0xb4)=0;
            B(row,0xb5)=0;
            B(row,0xb6)=(W(actor,0x1cfc)==0x20 && evaluate_character_resource_selector(actor,0x70)>0);
            B(row,0xb7)=0;
            B(row,0xb9)=0;
            H(row,0xba)=0;
            H(row,0xbc)=-1;
            H(row,0xbe)=0;
            process_resource_tree_character_fields(actor,P(P(actor,0x1544),8));
            scene=D_00470570;
            ++i;
            offset+=0x2020;
            row+=0xc0;
        } while(i<W(scene,0x88d8));
    }
}
