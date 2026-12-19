extern void FUN_001aa860(void *actor);
extern void FUN_001aa450(void *actor);
extern int FUN_001a9460(void *actor, short mask, short option);
extern int FUN_001a9230(void *actor, short mask);
extern int FUN_001a90e0(void *actor, short mask);

short FUN_001aaea0(void *actor, short mask)
{
    short first = 0;
    short second = 0;
    short third = 0;
    FUN_001aa860(actor);
    FUN_001aa450(actor);
    if ((mask & 0x0f) != 0) {
        first = 1;
        do {
            if (FUN_001a9460(actor, first, 0) != 0)
                break;
            first <<= 1;
        } while (first <= 8);
    }
    if ((mask & 0xf0) != 0) {
        second = 16;
        do {
            if (FUN_001a9230(actor, second) != 0)
                break;
            second <<= 1;
        } while (second <= 128);
    }
    if ((mask & 0x300) != 0) {
        third = 256;
        do {
            if (FUN_001a90e0(actor, third) != 0)
                break;
            third <<= 1;
        } while (third <= 512);
    }
    return (short)(mask & (third | (first | second)));
}
