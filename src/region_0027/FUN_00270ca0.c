#include "m2c_prelude.h"
typedef union {u128 alignment; f32 f[4];} MenuVector;
extern MenuVector D_00452F20,D_00452F30,D_00452F60;
extern f32 D_00452F40[],D_00452F44[];
extern f32 D_00470018;
typedef struct {u8 pad0[0x4C]; s32 chosen,group; u8 pad54[0x588]; s32 starts[48];} Menu;
extern u8 *D_004706CC;
extern Menu *D_004707FC;
extern void FUN_00136e80(u32,const void *,s32,u64,u64);
extern void append_vu_transform_packet(const f32 *);
extern void flush_render_packet_batch(void);
static inline s32 find_next(Menu *menu,s32 group) {
 s32 i; for(i=group+1;i<48;i++){if(menu->starts[i]>=0) return i;} return -1;
}
void FUN_00270ca0(void)
{
    MenuVector color,upper,lower;
    Menu *menu=D_004707FC;
    s32 group=menu->group;
    s32 first=(s32)((u32)menu->starts[group]-(u32)menu->chosen);
    s32 last;
    if(group<0x2F) {
        s32 next=find_next(menu,group);
        Menu *next_menu=D_004707FC;
        last=next_menu->starts[next]-next_menu->chosen;
        if(last>9) last=9;
    } else last=9;
    color=D_00452F60;
    if(first>0) {
        FUN_00136e80(0x900,&color,-1,0x44,0);
        {
            MenuVector *dst=&upper;
            MenuVector *src=&D_00452F20;
            /* VU0 macro code */
            asm volatile { lqc2 vf1,0(src)
                           sqc2 vf1,0(dst) }
        }
        upper.f[1]+=*(f32 *)(D_004706CC+4);
        append_vu_transform_packet(upper.f);
        {
            MenuVector *dst=&upper;
            MenuVector *src=&D_00452F30;
            /* VU0 macro code */
            asm volatile { lqc2 vf1,0(src)
                           sqc2 vf1,0(dst) }
        }
        upper.f[1]=*(f32 *)(D_004706CC+4)+(*D_00452F44+D_00470018*(f32)(first+1));
        append_vu_transform_packet(upper.f);
        flush_render_packet_batch();
    }
    if(last<9) {
        FUN_00136e80(0x900,&color,-1,0x44,0);
        {
            MenuVector *dst=&lower;
            MenuVector *src=&D_00452F20;
            /* VU0 macro code */
            asm volatile { lqc2 vf1,0(src)
                           sqc2 vf1,0(dst) }
        }
        lower.f[1]=*(f32 *)(D_004706CC+4)+(*D_00452F40+D_00470018*(f32)last);
        append_vu_transform_packet(lower.f);
        {
            MenuVector *dst=&lower;
            MenuVector *src=&D_00452F30;
            /* VU0 macro code */
            asm volatile { lqc2 vf1,0(src)
                           sqc2 vf1,0(dst) }
        }
        lower.f[1]+=*(f32 *)(D_004706CC+4);
        append_vu_transform_packet(lower.f);
        flush_render_packet_batch();
    }
}
