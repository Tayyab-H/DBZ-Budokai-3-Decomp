#include "m2c_prelude.h"

typedef struct tcb_record TcbRecord;
typedef void (*TcbCallback)(TcbRecord *);

s32 calloc_00124940(s32 alignment, s32 size);
char *strncpy_00128040(char *destination, const char *source, u32 count);
extern const char D_0045F5E0[], D_0045F5F0[];
extern s32 D_00470350, D_00470354, D_00470358, D_0047035C, D_00470360;
extern u8 *D_00470364;
extern u8 **D_00470368;
extern s32 D_0047036C, D_00470370, D_00470374, D_00470378, D_0047037C;
extern char D_0047E430[], D_0047E470[];
extern s32 D_0047E440[], D_0047E444[], D_0047E448[], D_0047E454[], D_0047E45C[];
extern TcbCallback D_0047E44C[], D_0047E450[], D_0047E48C[], D_0047E490[];
extern TcbRecord *D_0047E458[], *D_0047E494[];
extern s32 D_0047E480[], D_0047E484[], D_0047E488[], D_0047E498[], D_0047E49C[];

void initialize_tcb_list(s32 capacity, s32 stack_size)
{
  u8 *record;
  s32 i;
  s32 allocated_count;
  s32 configured_size;

  D_00470350 = 0;
  D_00470354 = 0;
  D_00470358 = 0;
  D_0047036C = 0;
  D_00470370 = 0;
  D_00470374 = 0;
  D_00470378 = 0;
  D_0047037C = 0;
  D_0047035C = (s32)(((u32)stack_size + 0x3FU) & ~0x3FU);
  D_00470360 = (u32)capacity;
  allocated_count = D_00470360;
  configured_size = D_0047035C;
  D_00470364 = (u8 *)calloc_00124940(0x40, allocated_count * (configured_size + 0x50));
  D_00470368 = (u8 **)calloc_00124940(0x40, D_00470360 * 4);

  strncpy_00128040(D_0047E430, D_0045F5E0, 0x10);
  *D_0047E448 = 0;
  *D_0047E454 = 0;
  *D_0047E458 = (TcbRecord *)D_0047E470;
  *D_0047E440 = 0;
  *D_0047E444 = 1;
  *D_0047E45C = 0x0D020A0C;
  { TcbCallback none = (TcbCallback)(void *)0; *D_0047E44C = none; }
  { TcbCallback none = (TcbCallback)(void *)0; *D_0047E450 = none; }

  strncpy_00128040(D_0047E470, D_0045F5F0, 0x10);
  *D_0047E488 = -1;
  *D_0047E494 = (TcbRecord *)D_0047E430;
  *D_0047E498 = 0;
  *D_0047E480 = 0;
  *D_0047E484 = 1;
  *D_0047E49C = 0x0D020A0C;
  { TcbCallback none = (TcbCallback)(void *)0; *D_0047E48C = none; }
  { TcbCallback none = (TcbCallback)(void *)0; *D_0047E490 = none; }

  record = D_00470364;
  i = 0;
  while (i < D_00470360) {
    u32 *guard;
    D_00470368[i] = record;
    { u8 *payload = record + 0x40; guard = (u32 *)(payload + D_0047035C); }
    *(u32 *)(record + 0x2C) = 0x0D020A0C;
    *guard = 0x0D020A0C;
    { u8 *next = record + 0x50; record = next + D_0047035C; }
    ++i;
  }
}
