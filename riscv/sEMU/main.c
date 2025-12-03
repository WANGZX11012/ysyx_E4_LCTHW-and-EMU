#include <stdio.h>
#include <stdint.h>

// 声明 emu.c 里定义的符号
extern void inst_cycle();
extern uint8_t PC;
extern uint8_t R[4];

int main() {

    uint8_t num;
    printf("enter the num\n");
    scanf("%hhu",&num);

    R[0] = num;

    for (int i = 0; i < 100; i++) {

        inst_cycle();
        printf("Step %d: PC=%d R0=%d R1=%d R2=%d R3=%d\n",
               i, PC, R[0], R[1], R[2], R[3]);
    }
    return 0;
}
