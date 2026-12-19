extern void * volatile D_0047054C;
extern int D_00470548;
extern int D_00470554;
extern volatile unsigned D_00470558;
extern void (*D_0047055C)(int, int);
extern void (* volatile D_00470560)(int, int);
extern int D_004704F8, D_004704FC;
extern char D_00492E10[];
#define CARD_BUFFER_SIZE (*(const int *)(const void *)D_00492E10)
extern int FUN_0011a470(int handle, void *data, int size);
extern void release_pool_block(void *memory);

void FUN_001a2c10(int command, int result)
{
    if (result >= 0) {
        D_00470558 += result;
        if (D_00470558 < (unsigned)CARD_BUFFER_SIZE) {
            int size = CARD_BUFFER_SIZE;
            int handle = D_00470554;
            void *buffer = D_0047054C;
            if (FUN_0011a470(handle, buffer, size) == 0) {
                D_004704F8 = 1;
                D_004704FC = 0;
                D_0047055C = FUN_001a2c10;
            } else {
                D_004704F8 = 3;
                D_00470560 = 0;
            }
            return;
        } else {
            D_004704F8 = 2;
            D_004704FC = D_00470558;
        }
    } else {
        D_004704F8 = 3;
        D_004704FC = result;
    }
    if (D_004704F8 == 2 && D_00470560 != 0) {
        D_00470560(command, result);
    } else {
        D_00470560 = 0;
        if (D_0047054C != 0 && D_00470548 != 0) {
            release_pool_block(D_0047054C);
        }
        D_0047054C = 0;
    }
}
