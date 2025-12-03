#include <stdio.h>
#include <stdint.h>

// 声明 mini.c 里定义的符号
extern void inst_cycle();
extern uint32_t PC;
extern uint32_t R[32];
extern uint8_t M[16777216];
extern uint32_t RAM[16777216];





int main(int argc, char * argv[])
{
    if (argc < 2) {
        printf("Usage: %s program.bin\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");   // 用二进制模式打开
    if (!fp) {
        perror("File open failed");
        return 1;
    }

    // 第一次读：读到 M
    size_t n1 = fread(M, 1, sizeof(M), fp);
    printf("Loaded %zu bytes into M\n", n1);

    // 文件指针回到开头
    fseek(fp, 0, SEEK_SET);

    // 第二次读：读到 RAM
    size_t n2 = fread((uint8_t*)RAM, 1, sizeof(RAM), fp);
    printf("Loaded %zu bytes into RAM\n", n2);

    fclose(fp);

     // 在 halt 结束处插入 ebreak
    uint32_t ebreak = 0x00100073;
    uint32_t halt_end = 0x1220; // 在 1220 后面的位置

    M[halt_end + 0] = (uint8_t)(ebreak & 0xFF);
    M[halt_end + 1] = (uint8_t)((ebreak >> 8) & 0xFF);
    M[halt_end + 2] = (uint8_t)((ebreak >> 16) & 0xFF);
    M[halt_end + 3] = (uint8_t)((ebreak >> 24) & 0xFF);


    // 执行指令若干周期
    for (int i = 0; i < 100000; i++) {
        inst_cycle();
    }

    // 示例：打印 R[10]（a0）
    printf("R[10] = 0x%08x (%d)\n", R[10], (int32_t)R[10]);
    printf("PC lst = 0x%08x \n",PC);
    return 0;
}
