typedef signed int s32;
typedef unsigned char u8;
extern u8 D_0047E3C0[], D_0047E3F0[], D_0047E400[], D_0047E410[];
extern s32 D_0047E2C0[], D_0047E418[];
extern u8 *D_0047E420[];
extern s32 *D_00470320;
extern volatile s32 D_00470324, D_00470328, D_0047032C, D_00470330;
extern u8 * volatile D_00470334;
extern s32 D_00470338, D_00470340;
extern volatile s32 D_0047033C;
extern u8 * volatile D_00470344;
extern volatile s32 D_00470348[2];
extern s32 sceSifCheckStatRpc(void *);
extern s32 sceSifCallRpc(void *,s32,s32,void *,s32,void *,s32,void *,void *);
extern s32 sif_dma_transfer(void *,s32,s32,s32);
extern void *memcpy(void *,const void *,unsigned int);
void service_sound_rpc_transfer(void) {
 s32 size;
 s32 reply;
 if (D_00470328 == 0) return;
 while (sceSifCheckStatRpc(D_0047E3C0)) {}
 if (sceSifCallRpc(D_0047E3C0,25,0,0,0,D_0047E2C0,4,0,0)<0) return;
 reply=D_0047E2C0[0];
 switch(D_00470328) {
 case 1:
 size=D_00470330-D_0047032C;
 if(size>0x8000) size=0x8000;
 else D_00470328=2;
 sif_dma_transfer(D_00470334+D_0047032C,D_00470338,size,1);
 D_0047032C+=size;
 if(D_00470328==1) return;
 case 2:
 if(D_00470324==0) {
 memcpy(D_00470320,D_0047E3F0,16);
 sceSifCallRpc(D_0047E3C0,5,1,D_00470320,16,0,0,0,0);
 } else {
 memcpy(D_00470320,D_0047E400,16);
 sceSifCallRpc(D_0047E3C0,18,1,D_00470320,16,0,0,0,0);
 }
 D_00470328=0;
 break;
 case 3:
 size=D_00470330-D_0047032C;
 if(size>0x8000) size=0x8000;
 else D_00470328=4;
 sif_dma_transfer(D_00470334+D_0047032C,D_00470338,size,1);
 D_0047032C+=size;
 break;
 case 4:
 size=D_0047E418[0];
 if(size<0x8000) D_00470328=6;
 else {
 D_00470340=size;
 D_00470328=5;
 size=0x8000;
 }
 { s32 dest = D_00470348[0];
 sif_dma_transfer(D_0047E420[0],dest,size,1); }
 memcpy(D_00470320,D_0047E410,32);
 D_0047033C=1;
 D_0047032C=size;
 D_00470344=D_0047E420[0];
 sceSifCallRpc(D_0047E3C0,24,3,D_00470320,32,0,0,0,0);
 break;
 case 5:
 if(reply==D_0047033C) break;
 size=D_00470340-D_0047032C;
 if(size>0x8000) size=0x8000;
 else D_00470328=6;
 sif_dma_transfer(D_00470344+D_0047032C,D_00470348[D_0047033C],size,1);
 { s32 *work = D_00470320;
 work[0]=D_0047033C;
 work[1]=size; }
 sceSifCallRpc(D_0047E3C0,26,3,D_00470320,16,0,0,0,0);
 D_0047032C+=size;
 D_0047033C^=1;
 break;
 case 6:
 if(reply==-1) D_00470328=0;
 break;
 }
}
