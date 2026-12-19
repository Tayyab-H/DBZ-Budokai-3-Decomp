#include "m2c_prelude.h"
s32 advance_pseudorandom_state();
extern s32 D_00470974;
extern s8 D_004B4B58[];
extern s8 D_005D0082[];
void FUN_002fd560(void) {
s32 start, j, off, i, end, bit;
s8 n;
s8 *p, *q;
i = 0;
if (0 < (1 << *D_005D0082)) {
off = 0;
do {
p = (s8 *)(D_00470974 + off + 0x2EC);
if (*(s16 *)(p + 10) == -1 && p[4] == 1) {
n = p[7];
if (n == *D_004B4B58) {
if ((i >> n) & 1) {
bit = 1 << n;
start = ((i - bit) >> n) << n;
end = start + bit;
j = start;
if (start < end) {
q = (s8 *)(D_00470974 + start * 20);
do {
if (q[0x2F3] == n) {
if (advance_pseudorandom_state(32, q, end) & 1) {
((s8 *)(D_00470974 + j * 20))[0x2F0] = 5;
p[7]++;
} else {
s8 *r = (s8 *)(D_00470974 + j * 20);
r[0x2F3]++;
p[4] = 5;
}
break;
}
j++;
q += 20;
} while (j < end);
}
if (j == start + (1 << p[7])) p[7]++;
} else {
bit = 1 << n;
start = ((i + bit) >> n) << n;
end = start + bit;
j = start;
if (start < end) {
q = (s8 *)(D_00470974 + start * 20);
do {
if (q[0x2F3] == n) {
if (advance_pseudorandom_state(32, q, end) & 1) {
((s8 *)(D_00470974 + j * 20))[0x2F0] = 5;
p[7]++;
} else {
s8 *r = (s8 *)(D_00470974 + j * 20);
r[0x2F3]++;
p[4] = 5;
}
break;
}
j++;
q += 20;
} while (j < end);
}
if (j == start + (1 << p[7])) p[7]++;
}
}
}
i++;
off += 20;
} while (i < (1 << *D_005D0082));
}
}
