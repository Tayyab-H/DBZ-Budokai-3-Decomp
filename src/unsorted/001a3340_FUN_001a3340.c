typedef struct PadRuntime {
    int port;
    int slot;
    int open_result;
    unsigned char state[0x1c];
    unsigned char *dma_buffer;
} PadRuntime;

extern unsigned char D_00492EC0[0x100];
extern unsigned char D_00492FC0[0x5c0];
extern PadRuntime D_00493580[8];
extern unsigned char D_00493700[8][0x400];
extern unsigned int D_00470564;
extern void *memset_001258f8(void *, int, unsigned int);
extern int scePadInit(int);
extern int sceMtapPortOpen_001a1b78(int);
extern int scePadPortOpen_00116978(int, int, void *);

void FUN_001a3340(void)
{
    int slot;
    int port;
    int index;
    int open_index;

    memset_001258f8(D_00492EC0, 0, sizeof(D_00492EC0));
    memset_001258f8(D_00492FC0, 0, sizeof(D_00492FC0));
    memset_001258f8(D_00493580, 0, sizeof(D_00493580));

    index = 0;
    for (slot = 0; slot < 4; slot++) {
        for (port = 0; port < 2; port++, index++) {
            D_00493580[index].port = port;
            D_00493580[index].slot = slot;
            D_00493580[index].dma_buffer = D_00493700[index];
        }
    }
    scePadInit(0);
    if (D_00470564 & 1U) {
        sceMtapPortOpen_001a1b78(0);
    }
    if (D_00470564 & 2U) {
        sceMtapPortOpen_001a1b78(1);
    }
    for (open_index = 0; open_index < 8; open_index++) {
        PadRuntime *pad = &D_00493580[open_index];
        pad->open_result = scePadPortOpen_00116978(pad->port, pad->slot, pad->dma_buffer);
    }
}
