// #include <stdint.h>
// #include <stdio.h>

// uint32_t PC = 0;     //全局变量   其他c也能看到并使用
// uint32_t R[32];     //32 regs
// uint8_t M[16777216]; //2^24     四个八位拼成一个32位指令 

// uint32_t RAM[16777216];  // 模拟数据内存（RAM）




// void inst_cycle() {
    
//     uint32_t inst = M[PC] 
//               | (M[PC+1] << 8) 
//               | (M[PC+2] << 16) 
//               | (M[PC+3] << 24);

//     int opcode = (inst >> 0) & 0x7f; //0b111_1111 inst[6:0]
//     int func3 = (inst >> 12) & 0x7;  //0b111 inst[14:12]
//     int func7 = (inst >> 25) & 0x7f; //inst [31:25]
//     printf("PC=0x%08x inst=0x%08x  sp=0x%08x ra=0x%08x a0=0x%08x tp=0x%08x gp=0x%08x\n",               \
//        PC, inst,  R[2], R[1],R[10],R[4],R[3]);
//     switch (opcode) 
//     {
//         case 0x33: 
//         { // opcode 0b011_0011
//             if (func3 == 0 && func7 == 0) //add 
//             {   
//                 printf("its add\n");
//                 uint8_t rd = (inst >> 7) & 0x1f; //0b1_1111  regnum
//                 uint8_t rs1 = (inst >> 15) & 0x1f;   //regnum
//                 uint8_t rs2 = (inst >> 20) & 0x1f;
//                 if(rd!=0)  //x0 excepted
//                 {
//                     R[rd] = R[rs1] + R[rs2];
//                 }
//                 PC += 4;   //pc add
//             }
//             else
//             break;

//             break;
//         }

//         case 0x13:  //0b001_0011  addi
//         {   
//             if(func3 == 0)
//             {   
//                 printf("its addi\n");
//                 uint8_t rd  = (inst >> 7) & 0x1f;
//                 uint8_t rs1 = (inst >> 15) & 0x1f;

//                 int imm = (inst >> 20) & 0xfff;       // 取立即数
//                 int imm12 = (int32_t)(imm << 20) >> 20; // 左移再右移，自动符号扩展
//                 printf("add num=0x%08x \n",imm12);
//                 R[rd] = R[rs1] + imm12;
                
//                 PC += 4;
//             }   
//             else
//             break;

//             break;
//         }

//         case 0x67:  //0b110_0111  jalr
//         {   
//             if(func3 == 0)
//             {   
//                 printf("its jalr\n");
//                 uint8_t rd  = (inst >> 7) & 0x1f;
//                 uint8_t rs1 = (inst >> 15) & 0x1f;
//                 printf("rd rs1 = %d ,%d\n",rd,rs1);
//                 int imm = (inst >> 20) & 0xfff;       // 取立即数
//                 int imm12 = (int32_t)(imm << 20) >> 20; // 左移再右移，自动符号扩展
                
//                 printf("imm = 0x%08x \n",imm12);

//                 printf("addr = 0x%08x\n",(R[rs1] + imm12));
//                 uint32_t tmp = PC;                  //store PC as temp
//                 PC = (R[rs1] + imm12) & 0xfffffffe; //最低位清零
//                 if(rd != 0)
//                 R[rd] = tmp + 4;

//             }   
//             else
//             break;

//             break;
//         }

//         case 0x03:  //0b000_0011  
//         {   
//             uint8_t rd  = (inst >> 7) & 0x1f;
//             uint8_t rs1 = (inst >> 15) & 0x1f;

//             int offset = (inst >> 20) & 0xfff;       // 取立即数
//             offset = (int32_t)(offset << 20) >> 20; // offset偏移 符号位扩展
//             uint32_t addr = offset + R[rs1];         // 计算有效地址

//             if(func3 == 4) //0b100 lbu
//             {   
//                 printf("its lbu\n");
//                 // 找到字所在的 RAM 元素
//                 uint32_t word = RAM[addr >> 2];          // addr/4
//                 uint32_t byte_offset = addr & 0x3;      //0b11   低两位决定字节位置
//                 uint8_t low_byte = (word >> (8 * byte_offset)) & 0xFF; //字节的选择
//                 if(rd != 0) 
//                 {
//                     R[rd] = (uint32_t)low_byte;          // 零扩展
//                 }
//                 PC += 4;
//             }   
//             else if(func3 == 2) //0b010 lw
//                 {   
//                     printf("its lw\n");
//                     uint32_t word = RAM[addr >> 2];          // 直接取整个 32 位字
//                     if(rd != 0) 
//                     {
//                         R[rd] = word;
//                     }
//                     PC += 4;
//                 }


//             break;
//         }


//         case 0x37: //0b011_0111 lui
//         {      
//             printf("its lui\n");
//             uint8_t rd  = (inst >> 7) & 0x1f;       //rd 
//             int imm20 = (inst >> 12) & 0xfffff;       // 取立即数 20bit
//             if(rd != 0)
//             {
//                 R[rd] = imm20 << 12;
//             }
            
//             PC += 4;
//             break;
//         }

//         case 0x23: //0b010_0011 sb and sw
//         {   
//             uint8_t rs1 = (inst >> 15) & 0x1f;   //regnum
//             uint8_t rs2 = (inst >> 20) & 0x1f;

//             int offset = ((inst >> 7) & 0x1f) | (((inst >> 25) & 0x7f) << 5) ; 
//                              // 0b0000_0001_1111            //0b_0000_0111_1111
//             offset = (int32_t)(offset << 20) >> 20; // offset偏移 符号位扩展
//             printf("offset after sext = 0x%08x\n",offset);
            
//             uint32_t addr = offset + R[rs1];  //addr
//             printf("reg is %d\n",R[rs1]);
//             printf(" addr 0x%08x\n",addr);

//              if(func3 == 0) //0b000 sb
//             {
//                 // 找到字所在的 RAM 元素    rs2=0?
//                 printf("its sb\n");
//                 uint32_t byte_offset = addr & 0x3;
//                 printf("byte_sext =%d\n",byte_offset);
//                 uint32_t mask = ~(0xFF << (8 * byte_offset));
//                 uint32_t data = (R[rs2] & 0xFF) << (8 * byte_offset);
                
//                 RAM[addr >> 2] = (RAM[addr >> 2] & mask) | data;
//                 PC += 4;
        
//             }   
//             else if(func3 == 2) //0b010 sw
//                 {   
//                     printf("its sw\n");
//                     uint32_t word = R[rs2];          // 直接取整个 32 位
//                     RAM[(addr >> 2)] = word;
//                     PC += 4;
//                 }
            

            
//             break;
//         }


//         default:
//             break;

//     }
// }     


#include <stdint.h>
#include <stdio.h>

// 全局状态
uint32_t PC = 0;          // 程序计数器（字节地址）
uint32_t R[32] = {0};     // 32 个寄存器，R[0] 始终为 0
uint8_t  M[16777216] = {0};  // 指令内存（小端），与 main.c 保持一致
uint32_t RAM[16777216] = {0}; // 数据内存，本质上我们按字节访问 (uint8_t*)RAM

// 工具函数：安全读取指令（从 M 中按小端取 32 位）
static uint32_t fetch32(uint32_t addr) {
    if (addr + 3 >= sizeof(M)) {
        // 越界取指，返回 NOP（可定义为 addi x0,x0,0）
        return 0x00000013u; // addi x0, x0, 0
    }
    return (uint32_t)M[addr]
         | ((uint32_t)M[addr + 1] << 8)
         | ((uint32_t)M[addr + 2] << 16)
         | ((uint32_t)M[addr + 3] << 24);
}

// 工具函数：字节级别读写数据内存
static inline uint8_t* ram_bytes(void) {
    return (uint8_t*)RAM;
}

static int ram_read8(uint32_t addr, uint8_t *val) {
    if (addr >= sizeof(RAM)) return 0;
    *val = ram_bytes()[addr];
    return 1;
}

static int ram_write8(uint32_t addr, uint8_t val) {
    if (addr >= sizeof(RAM)) return 0;
    ram_bytes()[addr] = val;
    return 1;
}

static int ram_read32(uint32_t addr, uint32_t *val) {
    if (addr + 3 >= sizeof(RAM)) return 0;
    uint8_t *b = ram_bytes();
    *val = (uint32_t)b[addr]
        | ((uint32_t)b[addr + 1] << 8)
        | ((uint32_t)b[addr + 2] << 16)
        | ((uint32_t)b[addr + 3] << 24);
    return 1;
}

static int ram_write32(uint32_t addr, uint32_t v) {
    if (addr + 3 >= sizeof(RAM)) return 0;
    uint8_t *b = ram_bytes();
    b[addr]     = (uint8_t)(v & 0xFF);
    b[addr + 1] = (uint8_t)((v >> 8) & 0xFF);
    b[addr + 2] = (uint8_t)((v >> 16) & 0xFF);
    b[addr + 3] = (uint8_t)((v >> 24) & 0xFF);
    return 1;
}

// 保证 x0 恒为 0
static inline void write_reg(uint32_t rd, uint32_t val) {
    if (rd == 0) return;
    R[rd] = val;
}

// 取字段宏
static inline uint32_t get_opcode(uint32_t insn) { return insn & 0x7F; }
static inline uint32_t get_rd(uint32_t insn)     { return (insn >> 7) & 0x1F; }
static inline uint32_t get_funct3(uint32_t insn) { return (insn >> 12) & 0x7; }
static inline uint32_t get_rs1(uint32_t insn)    { return (insn >> 15) & 0x1F; }
static inline uint32_t get_rs2(uint32_t insn)    { return (insn >> 20) & 0x1F; }
static inline uint32_t get_funct7(uint32_t insn) { return (insn >> 25) & 0x7F; }

// 立即数解码（RV32I）
static inline int32_t imm_i(uint32_t insn) {
    // bits [31:20], sign-extend
    int32_t imm = (int32_t)insn >> 20;
    return imm;
}

static inline int32_t imm_u(uint32_t insn) {
    // bits [31:12] << 12
    return (int32_t)(insn & 0xFFFFF000u);
}

static inline int32_t imm_s(uint32_t insn) {
    // store-type: imm[11:5]=bits[31:25], imm[4:0]=bits[11:7]
    int32_t imm = ((int32_t)((insn >> 25) & 0x7F) << 5) | ((int32_t)((insn >> 7) & 0x1F));
    // sign bit is bit 11 of composed imm, which came from bit 31 of insn
    if (imm & (1 << 11)) imm |= ~((1 << 12) - 1);
    return imm;
}

// 单步执行一个指令
void inst_cycle() {
    uint32_t pc = PC;
    uint32_t insn = fetch32(pc);

    uint32_t opcode = get_opcode(insn);
    uint32_t rd     = get_rd(insn);
    uint32_t funct3 = get_funct3(insn);
    uint32_t rs1    = get_rs1(insn);
    uint32_t rs2    = get_rs2(insn);
    uint32_t funct7 = get_funct7(insn);

    uint32_t next_pc = pc + 4; // 默认 PC 前进 4（你要求）

    switch (opcode) {
        case 0x13: { // OP-IMM: addi
            if (funct3 == 0x0) {
                int32_t imm = imm_i(insn);
                uint32_t src = R[rs1];
                write_reg(rd, (uint32_t)((int32_t)src + imm));
            }
            break;
        }
        case 0x33: { // OP: add
            if (funct3 == 0x0 && funct7 == 0x00) {
                uint32_t a = R[rs1];
                uint32_t b = R[rs2];
                write_reg(rd, a + b);
            }
            break;
        }
        case 0x03: { // LOAD: lbu, lw
            uint32_t base = R[rs1];
            int32_t imm   = imm_i(insn);
            uint32_t addr = base + (uint32_t)imm;
            if (funct3 == 0x4) { // LBU
                uint8_t v;
                if (ram_read8(addr, &v)) {
                    write_reg(rd, (uint32_t)v); // 零扩展
                }
            } else if (funct3 == 0x2) { // LW
                uint32_t v;
                if (ram_read32(addr, &v)) {
                    write_reg(rd, v);
                }
            }
            break;
        }
        case 0x23: { // STORE: sb, sw
            uint32_t base = R[rs1];
            int32_t imm   = imm_s(insn);
            uint32_t addr = base + (uint32_t)imm;
            if (funct3 == 0x0) { // SB
                uint8_t v = (uint8_t)(R[rs2] & 0xFF);
                ram_write8(addr, v);
            } else if (funct3 == 0x2) { // SW
                uint32_t v = R[rs2];
                ram_write32(addr, v);
            }
            break;
        }
        case 0x37: { // LUI
            int32_t imm = imm_u(insn);
            write_reg(rd, (uint32_t)imm);
            break;
        }
        case 0x67: { // JALR
            if (funct3 == 0x0) {
                int32_t imm = imm_i(insn);
                uint32_t t = PC + 4; // rd 写返回地址
                uint32_t target = (R[rs1] + (uint32_t)imm) & ~1u; // 对齐
                write_reg(rd, t);
                next_pc = target; // 跳转
            }
            break;
        }
        default:
            // 未实现指令：保持为 NOP（前进 PC），也可在此打印调试信息
            // printf("Unknown opcode 0x%02x at PC 0x%08x\n", opcode, pc);
            break;
    }

    PC = next_pc;
    R[0] = 0; // 再次确保 x0 = 0
}

