#include <stdint.h>
#include <stdio.h>

uint8_t PC = 0;     //全局变量   其他c也能看到并使用
uint8_t R[4];
uint8_t M[16];
   //ver2 用户输入加到的数
uint8_t M[16] = {
    0x90, // 10010000 -> li r1, 0   //ver2
    0x90, // 10010000 -> li r1, 0
    0xA0, // 10100000 -> li r2, 0
    0xB1, // 10110001 -> li r3, 1
    0x17, // 00010111 -> add r1, r1, r3
    0x29, // 00101001 -> add r2, r2, r1

    0xD1, // 11010001 -> bner0 r1, 4

    0b01100100, //    -> out rd = r2 rs2=r0 rs1=r1

    0xDF, // 11010111 -> bner0 r3, 7    
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};


void inst_cycle() {
    uint8_t inst = M[PC];
    int opcode = (inst >> 6) & 0b11;

    switch (opcode) 
    {
    case 0b00: { // add
        uint8_t rd  = (inst >> 4) & 0b11;
        uint8_t rs1 = (inst >> 2) & 0b11;
        uint8_t rs2 = (inst >> 0) & 0b11;
        R[rd] = R[rs1] + R[rs2];
        PC++;
        break;
    }

    case 0b10: 
    { // li
        uint8_t rd  = (inst >> 4) & 0b11;
        uint8_t imm = (inst >> 0) & 0b1111;
        R[rd] = imm;
        PC++;
        break;
    }

    case 0b11: 
    { // bner0
        uint8_t addr = (inst >> 2) & 0b1111;
        uint8_t rs2  = (inst >> 0) & 0b11;
        if (R[rs2] != R[0]) PC = addr;
        else PC++;
        break;
    }

    case 0b01:  //out
    {   
        uint8_t rd  = (inst >> 4) & 0b11;
        uint8_t rs1 = (inst >> 2) & 0b11;
        uint8_t rs2 = (inst >> 0) & 0b11;

        printf("result is %d\n",R[rd]);
        printf("rs1 is %d\n",R[rs1]);
        printf("rs2 is %d\n",R[rs2]);
        
        PC++;
        break;
    }

    default:
        break;
    
    }
}
