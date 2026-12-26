#include "m2c_prelude.h"
extern s32 FUN_001ac110(void);
extern void (*D_004682FC[])(void);
extern void (*D_00468300[])(void);
extern u8 *D_00470570;
extern s32 D_00470574;
extern s8 D_004B4B59[];
extern s8 D_004B4B63[];
extern s16 D_005C9F04[];
#define F(p,o) (*(f32 *)((p)+(o)))
#define I(p,o) (*(s32 *)((p)+(o)))
void FUN_001ad2e0(void) {
    u8 *scene=D_00470570;
    s32 ready;
    F(scene,0x8910)=F(scene,0x890c);
    F(D_00470570,0x890c)+=F(D_00470570,0x88f0);
    if (!(F(D_00470570,0x890c)<=100000000.0f)) {
        I(D_00470570,0x8910)=0;
        F(D_00470570,0x890c)=F(D_00470570,0x88f0);
    }
    ready=FUN_001ac110();
    if (!(F(scene,0x890c)<390.0f)) ready=1;
    if (ready) {
        switch (*(s16 *)(scene+0x7e2)) {
        case 0:
            D_004682FC[0]();
            break;
        case 1:
            D_00470574=2;
            D_004682FC[0]();
            break;
        case 2:
            if (I(scene,0x8904)>=0) {
                if (D_004B4B59[0]==0) {
                    if (I(scene,0x8904)==D_004B4B63[0]) D_00470574=-1;
                    else D_00470574=1;
                } else D_00470574=-1;
            } else {
                if (I(scene,0x8900)<0) D_00470574=0;
                else D_00470574=1;
            }
            D_00468300[0]();
            break;
        case 5:
            if (D_004B4B59[0]==0 || D_004B4B59[0]==3) {
                D_00470574=2;
                D_004682FC[0]();
            } else {
                if (D_005C9F04[0]<0) D_00470574=4;
                else if (I(scene,0x8904)>=0) D_00470574=-1;
                else if (I(scene,0x8900)<0) D_00470574=0;
                else D_00470574=1;
                D_00468300[0]();
            }
            break;
        }
    }
}
