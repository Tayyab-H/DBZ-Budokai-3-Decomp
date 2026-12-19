typedef struct { float x, y, z, w; } Vector;
typedef unsigned __int128 Quad;
typedef struct { Quad a, b; } Pair;
typedef struct { Vector d, e; } Tail;
typedef struct { Vector a; Pair pair; Tail tail; } Record;
extern Record D_0044FA60;
extern Record *D_004706CC;
void load_default_render_state_record(Record *destination)
{
    Record defaults = D_0044FA60;
    if (!destination) destination = D_004706CC;
    destination->a = defaults.a;
    destination->pair = defaults.pair;
    destination->tail = defaults.tail;
}
