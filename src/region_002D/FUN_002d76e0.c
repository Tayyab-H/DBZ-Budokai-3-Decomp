#include "m2c_prelude.h"
#include "render_node_graph.h"
typedef struct { u8 pad[0x14]; void **models; u8 gap[4]; void **timelines; } Assets;
typedef struct { u8 pad[8]; Assets *assets; u8 rest[0x484]; } Scene;
extern Scene *D_00470934;
#define STORE(off,src) (*(RenderRecordNode **)((u8*)scene+(off))=acquire_render_record_node(scene->assets->timelines[(src)/4],0.0f))
#define MODEL(off,src) (*(RenderRecordNode **)((u8*)scene+(off))=build_render_node_from_source(scene->assets->models[(src)/4],0.0f))
#define ACQ(off,src) (*(RenderRecordNode **)(cursor+(off))=acquire_render_record_node(*(void **)((u8 *)scene->assets->timelines+offset+(src)),0.0f))
void FUN_002d76e0(void)
{
 Scene *scene=D_00470934;
 STORE(0xac,0xe0);
 STORE(0xb0,0x1ec);
 MODEL(0xb4,0x28);
 MODEL(0xb8,0x2c);
 MODEL(0xbc,0x30);
 MODEL(0xc0,0x3c);
 { s32 i=0; s32 offset=0; u8 *cursor=(u8*)scene;
 do { ACQ(0xc4,0x574);
 i++; offset+=4; cursor+=4; } while(i<4); }
 { s32 offset; u8 *cursor; s32 i; i=0;offset=0;cursor=(u8*)scene;
 do { ACQ(0xd4,0x2ac);
 i++; offset+=4; cursor+=4; } while(i<8); }
 { s32 offset; u8 *cursor; s32 i; i=0;offset=0;cursor=(u8*)scene;
 do { ACQ(0xf4,0x53c);
 ACQ(0x108,0x52c);
 i++; offset+=4; cursor+=4; } while(i<2); }
 { s32 offset; u8 *cursor; s32 i; i=0;offset=0;cursor=(u8*)scene;
 do { ACQ(0xfc,0x520);
 i++; offset+=4; cursor+=4; } while(i<3); }
 { s32 j; s32 offset; u8 *cursor; s32 i; for(i=0;i<10;i++) { offset=i*4; j=0;cursor=(u8*)scene+offset;
   do { *(RenderRecordNode **)(cursor+0x110)=acquire_render_record_node(*(void **)((u8 *)&scene->assets->timelines[0xBB]+offset),0.0f); j++;cursor+=0x28;}while(j<8); } }
 { s32 offset; u8 *cursor; s32 i; i=0;offset=0;cursor=(u8*)scene;
 do {ACQ(0x26c,0x10c);ACQ(0x25c,0x5f0);i++;offset+=4;cursor+=4;}while(i<2); }
 STORE(0x250,0x584);
 { s32 offset; u8 *cursor; s32 i; i=1;offset=4;cursor=(u8*)scene+4;
 do {{ RenderRecordNode *node=acquire_render_record_node(*(void **)((u8 *)scene->assets->timelines+offset+0x588),0.0f);i++;*(RenderRecordNode **)(cursor+0x250)=node;}offset+=4;cursor+=4;}while(i<3); }
}
