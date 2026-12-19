typedef struct Player Player;
typedef struct Vtable {
    void (*f00)(Player *);
    void (*f04)(Player *);
    void (*f08)(Player *);
    void (*f0C)(Player *);
    void (*f10)(Player *);
    void (*f14)(Player *);
    void (*f18)(Player *);
    void (*f1C)(Player *);
} Vtable;
struct Player { Vtable *vt; };
typedef struct Slot {
    Player *obj;
    void *a;
    void *b;
    char pad[9];
    signed char c;
    char rest[0xF2];
} Slot;
extern Slot D_0047E0A0[];
extern signed char D_00470318[1];
extern int D_0047031C;
extern void release_pool_block(void *);
void reset_sofdec_playback_slots(void)
{
    int i;
    volatile Slot *s;
    i = 0;
    s = D_0047E0A0;
    for (; i <= 0; i++, s++) {
        if (s->obj != 0) {
            s->obj->vt->f1C(s->obj);
            s->obj->vt->f14(s->obj);
            release_pool_block(s->a);
            if (s->b != 0 && s->c != 0) {
                release_pool_block(s->b);
            }
            s->obj = 0;
        }
        D_00470318[i] = i;
    }
    D_0047031C = 1;
}
