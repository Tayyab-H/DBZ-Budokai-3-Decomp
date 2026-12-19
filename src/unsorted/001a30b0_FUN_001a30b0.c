extern void * volatile D_0047054C;
extern int D_00470548;
extern int D_00470554;
extern int D_00470558;
extern void (*D_0047055C)(int, int);
extern void (*D_00470560)(int, int);
extern int D_004704F0, D_004704F4, D_004704F8, D_004704FC;
extern char D_00492E10[];
#define CARD_BUFFER_SIZE (*(const int *)(const void *)D_00492E10)
extern const char D_004680D8[];
extern void FUN_001a2c10(int command, int result);
extern void FUN_001a31b0(int, int);
extern unsigned char *allocate_pool_block(int size, unsigned arena, const char *note, int line);
extern int FUN_0011a470(int handle, void *data, int size);
extern void release_pool_block(void *memory);

void FUN_001a30b0(void)
{
    int size;
    int handle;
    void *buffer;
    if (D_0047054C == 0) {
        D_0047054C = allocate_pool_block(CARD_BUFFER_SIZE, 0, D_004680D8, 2015);
        if (D_0047054C == 0) {
            D_004704F8 = 3;
            D_00470560 = 0;
            return;
        }
    }
    size = CARD_BUFFER_SIZE;
    handle = D_00470554;
    buffer = D_0047054C;
    if (FUN_0011a470(handle, buffer, size) == 0) {
        D_00470558 = 0;
        D_004704F0 = 5;
        D_004704F4 = 5;
        D_004704F8 = 1;
        D_004704FC = 0;
        D_0047055C = FUN_001a2c10;
        D_00470560 = FUN_001a31b0;
    } else {
        D_004704F8 = 3;
        D_00470560 = 0;
        if (D_0047054C != 0 && D_00470548 != 0) {
            release_pool_block(D_0047054C);
        }
        D_0047054C = 0;
    }
}
