#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

uint32_t PC = 0;     //全局变量   其他c也能看到并使用
uint32_t R[32];     //32 regs
uint8_t M[16777216]; //2^24     四个八位拼成一个32位指令 

uint32_t RAM[16777216];  // 模拟数据内存（RAM）




void inst_cycle() {
    
    uint32_t inst = M[PC] 
              | (M[PC+1] << 8) 
              | (M[PC+2] << 16) 
              | (M[PC+3] << 24);

    int opcode = (inst >> 0) & 0x7f; //0b111_1111 inst[6:0]
    int func3 = (inst >> 12) & 0x7;  //0b111 inst[14:12]
    int func7 = (inst >> 25) & 0x7f; //inst [31:25]
    printf("PC=0x%08x inst=0x%08x  sp=0x%08x ra=0x%08x a0=0x%08x tp=0x%08x gp=0x%08x\n",               \
       PC, inst,  R[2], R[1],R[10],R[4],R[3]);
    switch (opcode) 
    {
        case 0x33: 
        { // opcode 0b011_0011
            if (func3 == 0 && func7 == 0) //add 
            {   
                printf("its add\n");
                uint8_t rd = (inst >> 7) & 0x1f; //0b1_1111  regnum
                uint8_t rs1 = (inst >> 15) & 0x1f;   //regnum
                uint8_t rs2 = (inst >> 20) & 0x1f;
                if(rd!=0)  //x0 excepted
                {
                    R[rd] = R[rs1] + R[rs2];
                }
                PC += 4;   //pc add
            }
            else
            break;

            break;
        }

        case 0x13:  //0b001_0011  addi
        {   
            if(func3 == 0)
            {   
                printf("its addi\n");
                uint8_t rd  = (inst >> 7) & 0x1f;
                uint8_t rs1 = (inst >> 15) & 0x1f;

                int imm = (inst >> 20) & 0xfff;       // 取立即数
                int imm12 = (int32_t)(imm << 20) >> 20; // 左移再右移，自动符号扩展
                printf("add num=0x%08x \n",imm12);
                R[rd] = R[rs1] + imm12;
                
                PC += 4;
            }   
            else
            break;

            break;
        }

        case 0x67:  //0b110_0111  jalr
        {   
            if(func3 == 0)
            {   
                printf("its jalr\n");
                uint8_t rd  = (inst >> 7) & 0x1f;
                uint8_t rs1 = (inst >> 15) & 0x1f;
                printf("rd rs1 = %d ,%d\n",rd,rs1);
                int imm = (inst >> 20) & 0xfff;       // 取立即数
                int imm12 = (int32_t)(imm << 20) >> 20; // 左移再右移，自动符号扩展
                
                printf("imm = 0x%08x \n",imm12);

                printf("addr = 0x%08x\n",(R[rs1] + imm12));
                uint32_t tmp = PC;                  //store PC as temp
                PC = (R[rs1] + imm12) & 0xfffffffe; //最低位清零
                if(rd != 0)
                R[rd] = tmp + 4;

            }   
            else
            break;

            break;
        }

        case 0x03:  //0b000_0011  
        {   
            uint8_t rd  = (inst >> 7) & 0x1f;
            uint8_t rs1 = (inst >> 15) & 0x1f;

            int offset = (inst >> 20) & 0xfff;       // 取立即数
            offset = (int32_t)(offset << 20) >> 20; // offset偏移 符号位扩展
            uint32_t addr = offset + R[rs1];         // 计算有效地址

            if(func3 == 4) //0b100 lbu
            {   
                printf("its lbu\n");
                // 找到字所在的 RAM 元素
                uint32_t word = RAM[addr >> 2];          // addr/4
                uint32_t byte_offset = addr & 0x3;      //0b11   低两位决定字节位置
                uint8_t low_byte = (word >> (8 * byte_offset)) & 0xFF; //字节的选择
                if(rd != 0) 
                {
                    R[rd] = (uint32_t)low_byte;          // 零扩展
                }
                PC += 4;
            }   
            else if(func3 == 2) //0b010 lw
                {   
                    printf("its lw\n");
                    uint32_t word = RAM[addr >> 2];          // 直接取整个 32 位字
                    if(rd != 0) 
                    {
                        R[rd] = word;
                    }
                    PC += 4;
                }


            break;
        }


        case 0x37: //0b011_0111 lui
        {      
            printf("its lui\n");
            uint8_t rd  = (inst >> 7) & 0x1f;       //rd 
            int imm20 = (inst >> 12) & 0xfffff;       // 取立即数 20bit
            if(rd != 0)
            {
                R[rd] = imm20 << 12;
            }
            
            PC += 4;
            break;
        }

        case 0x23: //0b010_0011 sb and sw
        {   
            uint8_t rs1 = (inst >> 15) & 0x1f;   //regnum
            uint8_t rs2 = (inst >> 20) & 0x1f;

            int offset = ((inst >> 7) & 0x1f) | (((inst >> 25) & 0x7f) << 5) ; 
                             // 0b0000_0001_1111            //0b_0000_0111_1111
            offset = (int32_t)(offset << 20) >> 20; // offset偏移 符号位扩展
            printf("offset after sext = 0x%08x\n",offset);
            
            uint32_t addr = offset + R[rs1];  //addr
            printf("reg is %d\n",R[rs1]);
            printf(" addr 0x%08x\n",addr);

             if(func3 == 0) //0b000 sb
            {
                // 找到字所在的 RAM 元素    rs2=0?
                printf("its sb\n");
                uint32_t byte_offset = addr & 0x3;
                printf("byte_sext =%d\n",byte_offset);
                uint32_t mask = ~(0xFF << (8 * byte_offset));
                uint32_t data = (R[rs2] & 0xFF) << (8 * byte_offset);
                
                RAM[addr >> 2] = (RAM[addr >> 2] & mask) | data;
                PC += 4;
        
            }   
            else if(func3 == 2) //0b010 sw
                {   
                    printf("its sw\n");
                    uint32_t word = R[rs2];          // 直接取整个 32 位
                    RAM[(addr >> 2)] = word;
                    PC += 4;
                }
            

            
            break;
        }

        case 0x73:
        {
            if(inst == 0x00100073)  //ebreak 
            {
                if (R[10] == 0) 
                {
                    printf("HIT GOOD TRAP\n");
                } 
                else 
                {
                    printf("HIT BAD TRAP (a0=%d)\n", (int32_t)R[10]);
                }
                // 停止仿真：可以直接退出进程
                exit(0);
            }

        }



        default:
            break;

    }
}