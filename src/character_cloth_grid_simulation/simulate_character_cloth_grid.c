#include "m2c_prelude.h"
typedef union {u128 align; f32 f[4];} Vec;
typedef struct {Vec current,previous;u8 pad20[0x20];Vec force;u8 pad50[0x18];f32 weight;u8 pad6C[4];u32 flags;u8 pad74[12];} Vertex;
typedef struct {Vertex *first,*second;u8 pad08[8];} Edge;
typedef struct {Vec force,direction;u8 pad20[0x24];f32 magnitude;u8 pad48[8];Edge *edges;Vertex *vertices;s32 bytes,edge_count;u8 pad60[8];s16 iterations,vertex_count;u8 pad6C[0x10];u8 *spheres;} Grid;
extern Grid *D_0047058C; extern u8 D_70000050[];
extern void SyncDCache_0010ab58(void *,void *);
extern void InvalidDCache_0010ac98(void *,void *);
extern void queue_to_spr_dma_transfer(u32,const void *,u32,s32);
extern void queue_from_spr_dma_transfer(void *,u32,u32,s32);
extern void scale_vector4(f32,f32 *,const f32 *);
extern f32 squared_length_xyz(const f32 *);
extern void resolve_character_cloth_sample_collisions(void);
extern void integrate_character_cloth_vertices(void);
extern void constrain_character_cloth_layer_spacing(void);
extern void rebuild_character_cloth_surface_normals(void);
static inline void add_force(Vertex *v,const Vec *source) {
    Vec *to=&v->force;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(to)
        lqc2 vf2,0(source)
        vadd.xyz vf1,vf1,vf2
        sqc2 vf1,0(to)
    }
}
static inline void relocate_grid(Grid *scratch,u32 scratch_address,u32 original_address) {
    Edge *edge; s32 n;
    edge=scratch->edges;
    n=scratch->edge_count;
    scratch->edges=(Edge *)(scratch_address+((u32)edge-original_address));
    scratch->vertices=(Vertex *)(scratch_address+((u32)scratch->vertices-original_address));
    scratch->spheres=(u8 *)(scratch_address+((u32)scratch->spheres-original_address));
    edge=scratch->edges;
    do {
        edge->first=(Vertex *)(scratch_address+((u32)edge->first-original_address));
        edge->second=(Vertex *)(scratch_address+((u32)edge->second-original_address));
        --n;edge++;
    }while(n);
}
void simulate_character_cloth_grid(void *grid_data) {
    Grid *grid=grid_data;
    Vec scaled,work; Grid *original,*cache_begin; u32 original_address;u32 spr_base;  Edge *edge; s32 size,n,steps; u8 *last;
    if(grid==0)return;size=grid->bytes;original=grid;cache_begin=grid;original_address=(u32)grid;spr_base=0;last=(u8 *)grid+size-1;SyncDCache_0010ab58(cache_begin,last);queue_to_spr_dma_transfer(spr_base,grid,size>>4,1);spr_base=0x70000000u;grid=(Grid *)spr_base;relocate_grid(grid,spr_base,original_address);
    D_0047058C=grid;
    steps=grid->iterations;
    do {
        Grid *live=D_0047058C;
        Vertex *v;
        s32 count;
        scale_vector4(60.0f*live->magnitude,scaled.f,live->direction.f);
        if(squared_length_xyz(scaled.f)!=0.0f) {
            v=live->vertices;count=live->vertex_count;
            do {
                if(!(v->flags&1)) {
                    scale_vector4(v->weight,work.f,scaled.f);
                    {Vec *to=&v->force;const Vec *source=&work;
                    /* VU0 macro code */
                    asm volatile {lqc2 vf1,0(to)
                                  lqc2 vf2,0(source)
                                  vadd.xyz vf1,vf1,vf2
                                  sqc2 vf1,0(to)}
                    }
                }
                --count;v++;
            }while(count);
        }
{Grid *live2=D_0047058C;Vertex *v2=live2->vertices;s32 count2=live2->vertex_count;
        do {if(!(v2->flags&1))add_force(v2,&live2->force);--count2;v2++;}while(count2);}
        resolve_character_cloth_sample_collisions();
        integrate_character_cloth_vertices();
        constrain_character_cloth_layer_spacing();
        --steps;
    }while(steps);
    rebuild_character_cloth_surface_normals();
    {Vertex *v=grid->vertices;s32 count=grid->vertex_count;
     do {
        Vec *to=&v->previous; Vec *from=&v->current;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(from)
                      sqc2 vf1,0(to)}
        --count;v++;
     }while(count);
    }
    edge=grid->edges;n=grid->edge_count;
    grid->edges=(Edge *)(original_address+((u32)edge-spr_base));
    grid->vertices=(Vertex *)(original_address+((u32)grid->vertices-spr_base));
    grid->spheres=(u8 *)(original_address+((u32)grid->spheres-spr_base));
    do {
        edge->first=(Vertex *)(original_address+((u32)edge->first-spr_base));
        edge->second=(Vertex *)(original_address+((u32)edge->second-spr_base));
        --n;edge++;
    }while(n);
    InvalidDCache_0010ac98(cache_begin,last);
    queue_from_spr_dma_transfer(original,(u32)grid,size>>4,1);
}


