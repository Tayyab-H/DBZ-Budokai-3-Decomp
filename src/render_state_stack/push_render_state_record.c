typedef struct { float x, y, z, w; } Vec4;
typedef unsigned __int128 Block;
typedef struct { Block b, c; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
extern RenderStateRecord *D_004706CC;
extern unsigned int D_004706D4;
void push_render_state_record(const RenderStateRecord *source)
{
    RenderStateRecord *current;
    if (!source) source = D_004706CC;
    current = D_004706CC;
    D_004706CC = current + 1;
    current[1].a = source->a;
    current[1].pair = source->pair;
    current[1].d = source->d;
    current[1].e = source->e;
    D_004706D4++;
}
