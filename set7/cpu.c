#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "cpu.h"

const int KB_16 = 16384;
const int MAX_MEMORY = KB_16 * 4;

struct CPU {
    uint8_t A, X, Y, SP, P;
    uint16_t PC;
    uint8_t* memory;
};

// // printf("rom size: %d, chr size: %d, trainer: %d\n", prg_rom_size, chr_rom_size, trainer);
// addr range   size

// $0000–$07FF 	$0800 	2 KB internal RAM

// $0800–$0FFF 	$0800
// $1000–$17FF 	$0800   Mirrors of $0000–$07FF
// $1800–$1FFF 	$0800

// $2000–$2007 	$0008 	NES PPU registers

// $2008–$3FFF 	$1FF8 	Mirrors of $2000–$2007 (repeats every 8 bytes)

// $4000–$4017 	$0018 	NES APU and I/O registers

// $4018–$401F 	$0008 	APU and I/O functionality that is normally disabled. See CPU Test Mode.

// $4020–$FFFF  $BFE0   Unmapped. Available for cartridge use.
// $6000–$7FFF  $2000   Usually cartridge RAM, when present.
// $8000–$FFFF  $8000   Usually cartridge ROM and mapper registers.


// 1 Header (16 bytes)
// 2 Trainer, if present (0 or 512 bytes)
// 3 PRG ROM data (16384 * x bytes)
// 4 CHR ROM data, if present (8192 * y bytes)
// 5 PlayChoice INST-ROM, if present (0 or 8192 bytes)
// 6 PlayChoice PROM, if present (16 bytes Data, 16 bytes CounterOut) (this is often missing; see PC10 ROM-Images for details)

CPU* cpu_init(char *filename) {
    CPU* new_cpu = malloc(sizeof(CPU));

    new_cpu->A = new_cpu->X = new_cpu->Y = 0x00;
    new_cpu->PC = 0xc000;
    new_cpu->SP = 0xfd;
    new_cpu->P = 0x24;
    new_cpu->memory = malloc(MAX_MEMORY);

    FILE* file = fopen(filename, "rb");

    uint8_t header[16];

    fread(header, 1, sizeof(header), file);

    uint8_t prg_rom_size = header[4]; // number of 16KB segments
    uint8_t flags_6 = header[6];

    uint16_t trainer_bytes = 0;

    if ((flags_6 & 4) != 0) trainer_bytes = 512;

    fseek(file, 16 + trainer_bytes, SEEK_SET);  // set file pos at the start of prg rom
    fread(new_cpu->memory + new_cpu->PC, 1, KB_16 * prg_rom_size, file);

    return new_cpu;
}

static uint8_t read8(CPU *cpu, uint16_t addr) {
    return cpu->memory[addr];
}

static uint16_t read16(CPU *cpu, uint16_t addr) {
    return (read8(cpu, addr + 1) << 8) | read8(cpu, addr);
}

static void write8(CPU *cpu, uint8_t val, uint16_t addr) {
    cpu->memory[addr] = val;
}

static uint16_t get_addr(CPU *cpu, AddrMode mode) {
    uint16_t pc = cpu->PC;
    
    switch (mode) {
    case IMPLICIT:
        return 0;
    case ACCUMULATOR:
        return 0;
    case IMMEDIATE:
        return pc + 1;
    case ZERO_PAGE:
        return read8(cpu, pc + 1);
    case ZERO_PAGE_X:
        // val = PEEK((arg + X) % 256)
        return (read8(cpu, pc + 1) + cpu->X) % 256;
    case ZERO_PAGE_Y:
        // val = PEEK((arg + Y) % 256)
        return (read8(cpu, pc + 1) + cpu->Y) % 256;
    case ABSOLUTE:
        return read16(cpu, pc + 1);
    case ABSOLUTE_X:
        // val = PEEK(arg + X)
        return read16(cpu, pc + 1) + cpu->X;
    case ABSOLUTE_Y:
        // val = PEEK(arg + Y)
        return read16(cpu, pc + 1) + cpu->Y;
    case INDIRECT:
        uint16_t ptr = read16(cpu, pc + 1);

        uint8_t indir_low = read8(cpu, ptr);

        uint16_t indir_high_addr = (ptr & 0xFF00) | ((ptr + 1) & 0x00FF);

        uint8_t indir_high = read8(cpu, indir_high_addr);

        return (indir_high << 8) | indir_low;

    case ZERO_PAGE_I_X:
        // val = PEEK(PEEK((arg + X) % 256) + PEEK((arg + X + 1) % 256) * 256)
        uint8_t l_x = (read8(cpu, pc + 1) + cpu->X) % 256;
        uint8_t h_x = (read8(cpu, pc + 1) + cpu->X + 1) % 256;
        return read8(cpu, l_x) + (read8(cpu, h_x) * 256);
    case ZERO_PAGE_I_Y:
        // val = PEEK(PEEK(arg) + PEEK((arg + 1) % 256) * 256 + Y)
        uint8_t l_y = read8(cpu, pc + 1);
        uint8_t h_y = (read8(cpu, pc + 1) + 1) % 256;
        return read8(cpu, l_y) + read8(cpu, h_y) * 256 + cpu->Y;
    case RELATIVE:
        return pc + 2 + (int8_t)read8(cpu, pc + 1);
    }
}

static void set_flag_bit(CPU *cpu, uint8_t bit, uint8_t i) {
    if (bit == 0) cpu->P = cpu->P & (0xFF - (1 << i));
    else cpu->P = cpu->P | (1 << i);
}

static void update_zn(CPU *cpu, uint8_t val) {
    set_flag_bit(cpu, !val, FLAG_Z);
    set_flag_bit(cpu, val & (1 << FLAG_N), FLAG_N);
}

static bool check_flag(CPU *cpu, uint8_t flag) {
    return (cpu->P & (1 << flag)) > 0;
}

static bool branch_if(CPU *cpu, Operation op) {
    bool res;

    switch (op) {
        case BCS: res = check_flag(cpu, FLAG_C); break;
        case BCC: res = !check_flag(cpu, FLAG_C); break;
        
        case BEQ: res = check_flag(cpu, FLAG_Z); break;
        case BNE: res = !check_flag(cpu, FLAG_Z); break;

        case BMI: res = check_flag(cpu, FLAG_N); break;
        case BPL: res = !check_flag(cpu, FLAG_N); break;

        case BVS: res = check_flag(cpu, FLAG_V); break;
        case BVC: res = !check_flag(cpu, FLAG_V); break;
    }

    return res;
}

void cpu_step(CPU *cpu) {
    // Access 	    LDA 	STA 	LDX 	STX 	LDY 	STY 		
    // Transfer 	TAX 	TXA 	TAY 	TYA 		
    // Arithmetic 	ADC 	SBC 	INC 	DEC 	INX 	DEX 	INY 	DEY
    // Shift 	    ASL 	LSR 	ROL 	ROR 	
    // Bitwise 	    AND 	ORA 	EOR 	BIT 	
    // Compare 	    CMP 	CPX 	CPY 	
    // Branch 	    BCC 	BCS 	BEQ 	BNE 	BPL 	BMI 	BVC 	BVS
    // Jump 	    JMP 	JSR 	RTS 	BRK 	RTI 	
    // Stack 	    PHA 	PLA 	PHP 	PLP 	TXS 	TSX 	
    // Flags 	    CLC 	SEC 	CLI 	SEI 	CLD 	SED 	CLV 	
    // Other 	    NOP 	
    
    uint8_t data = cpu->memory[cpu->PC];
    Opcode* opc = &opcode_table[data];

    bool incr_pc = true;

    switch (opc->op) {
        case ADC:
            // printf("ADC\n");

            uint8_t adc_mem = cpu->memory[get_addr(cpu, opc->mode)];
            uint8_t adc_carry = check_flag(cpu, FLAG_C);

            uint16_t adc_res = cpu->A + adc_mem + adc_carry;

            set_flag_bit(cpu, adc_res > 0xFF, FLAG_C);

            set_flag_bit(
                cpu,
                ~(cpu->A ^ adc_mem) & (cpu->A ^ adc_res) & 0x80,
                FLAG_V
            );

            cpu->A = (uint8_t)adc_res;

            update_zn(cpu, cpu->A);
            break;

        case AND:
            // printf("AND\n");

            cpu->A = cpu->A & cpu->memory[get_addr(cpu, opc->mode)];

            update_zn(cpu, cpu->A);
            break;

        case ASL:
            // printf("ASL\n");

            uint8_t asl_val;
            uint16_t asl_addr;

            if (opc->mode == ACCUMULATOR) {
                asl_val = cpu->A;
            } else {
                asl_addr = get_addr(cpu, opc->mode);
                asl_val = cpu->memory[asl_addr];
            }

            set_flag_bit(cpu, asl_val & (1 << 7), FLAG_C);

            asl_val <<= 1;
            
            set_flag_bit(cpu, asl_val == 0, FLAG_Z);
            set_flag_bit(cpu, asl_val & (1 << 7), FLAG_N);
            
            if (opc->mode == ACCUMULATOR) cpu->A = asl_val;
            else cpu->memory[asl_addr] = asl_val;

            break;

        case BCC:
        case BCS:
        case BEQ:
        case BNE:
        case BPL:
        case BMI:
        case BVC:
        case BVS:
            // printf("Branch %d\n", opc->op);
            if (branch_if(cpu, opc->op)) {
                cpu->PC = get_addr(cpu, opc->mode);

                incr_pc = false;
            }
            break;
        
        case BRK:
            // printf("BRK\n");

            break;

        case BIT:
            // printf("BIT\n");

            uint8_t bit_mem = cpu->memory[get_addr(cpu, opc->mode)];
            uint8_t bit_val = cpu->A & bit_mem;

            set_flag_bit(cpu, !bit_val, FLAG_Z);
            set_flag_bit(cpu, bit_mem & (1 << FLAG_N), FLAG_N);
            set_flag_bit(cpu, bit_mem & (1 << FLAG_V), FLAG_V);
            break;

        case CLC:
            // printf("CLC\n");

            set_flag_bit(cpu, 0, FLAG_C);

            break;

        case CLD:
            // printf("CLD\n");

            set_flag_bit(cpu, 0, FLAG_D);
            break;

        case CLI:
            // printf("CLI\n");

            break;

        case CLV:
            // printf("CLV\n");
            
            set_flag_bit(cpu, 0, FLAG_V);
            break;

        case CMP:
            // printf("CMP\n");

            uint8_t val = cpu->memory[get_addr(cpu, opc->mode)];
            
            set_flag_bit(cpu, cpu->A >= val, FLAG_C);
            set_flag_bit(cpu, cpu->A == val, FLAG_Z);
            set_flag_bit(cpu, (cpu->A - val) & (1 << FLAG_N), FLAG_N);
            break;

        case CPX:
            // printf("CPX\n");
            
            uint8_t cpx = cpu->memory[get_addr(cpu, opc->mode)];
            
            set_flag_bit(cpu, cpu->X >= cpx, FLAG_C);
            set_flag_bit(cpu, cpu->X == cpx, FLAG_Z);
            set_flag_bit(cpu, (cpu->X - cpx) & (1 << FLAG_N), FLAG_N);
            break;

        case CPY:
            // printf("CPY\n");
            
            uint8_t cpy_mem = cpu->memory[get_addr(cpu, opc->mode)];
            
            set_flag_bit(cpu, cpu->Y >= cpy_mem, FLAG_C);
            set_flag_bit(cpu, cpu->Y == cpy_mem, FLAG_Z);
            set_flag_bit(cpu, (cpu->Y - cpy_mem) & (1 << FLAG_N), FLAG_N);
            break;

        case DEC:
            // printf("DEC\n");

            cpu->memory[get_addr(cpu, opc->mode)]--;          

            update_zn(cpu, cpu->memory[get_addr(cpu, opc->mode)]);
            break;

        case DEX:
            // printf("DEX\n");
            cpu->X--;
            update_zn(cpu, cpu->X);
            break;

        case DEY:
            // printf("DEY\n");
            cpu->Y--;
            update_zn(cpu, cpu->Y);
            break;

        case EOR:
            // printf("EOR\n");

            cpu->A = cpu->A ^ cpu->memory[get_addr(cpu, opc->mode)];

            update_zn(cpu, cpu->A);
            break;

        case INC:
            // printf("INC\n");

            cpu->memory[get_addr(cpu, opc->mode)]++;          

            update_zn(cpu, cpu->memory[get_addr(cpu, opc->mode)]);

            break;

        case INX:
            // printf("INX\n");
            cpu->X++;
            update_zn(cpu, cpu->X);
            break;

        case INY:
            // printf("INY\n");
            cpu->Y++;
            update_zn(cpu, cpu->Y);
            break;

        case JMP:
            // printf("JMP\n");

            cpu->PC = get_addr(cpu, opc->mode);

            incr_pc = false;
            break;

        case JSR:
            // printf("JSR\n");

            uint16_t h_l = cpu->PC + 2;

            cpu->memory[0x0100 + cpu->SP] = h_l >> 8;
            cpu->SP--;

            cpu->memory[0x0100 + cpu->SP] = h_l & 0xFF;
            cpu->SP--;

            cpu->PC = get_addr(cpu, opc->mode);

            incr_pc = false;
            break;

        case LDA:
            // printf("LDA\n");

            cpu->A = read16(cpu, get_addr(cpu, opc->mode));
            
            update_zn(cpu, cpu->A);

            break;

        case LDX:
            // printf("LDX\n");

            cpu->X = read16(cpu, get_addr(cpu, opc->mode));

            update_zn(cpu, cpu->X);
            break;

        case LDY:
            // printf("LDY\n");

            cpu->Y = read16(cpu, get_addr(cpu, opc->mode));

            update_zn(cpu, cpu->Y);
            break;

        case LSR:
            // printf("LSR\n");

            uint8_t lsr_val;
            uint16_t lsr_addr;

            if (opc->mode == ACCUMULATOR) {
                lsr_val = cpu->A;
            } else {
                lsr_addr = get_addr(cpu, opc->mode);
                lsr_val = cpu->memory[lsr_addr];
            }

            set_flag_bit(cpu, lsr_val & 1, FLAG_C);

            lsr_val >>= 1;
            
            set_flag_bit(cpu, lsr_val == 0, FLAG_Z);
            set_flag_bit(cpu, 0, FLAG_N);
            
            if (opc->mode == ACCUMULATOR) cpu->A = lsr_val;
            else cpu->memory[lsr_addr] = lsr_val;
            break;

        case NOP:
            // printf("NOP\n");

            break;

        case ORA:
            // printf("ORA\n");

            cpu->A = cpu->A | cpu->memory[get_addr(cpu, opc->mode)];

            update_zn(cpu, cpu->A);
            break;

        case PHA:
            // printf("PHA\n");

            cpu->memory[0x0100 + cpu->SP] = cpu->A;
            cpu->SP--;
            break;

        case PHP:
            // printf("PHP\n");

            cpu->memory[0x0100 + cpu->SP] = cpu->P | 0x30; // push NV11DIZC
            cpu->SP--;
            break;

        case PLA:
            // printf("PLA\n");

            cpu->SP++;
            cpu->A = cpu->memory[0x0100 + cpu->SP];

            update_zn(cpu, cpu->A);
            break;

        case PLP:
            // printf("PLP\n");

            cpu->SP++;
            cpu->P = (cpu->memory[0x0100 + cpu->SP] & 0xCF) | 0x20; // pull NVxxDIZC
            break;

        case ROL:
            // printf("ROL\n");

            uint8_t rol_val;
            uint16_t rol_addr;

            if (opc->mode == ACCUMULATOR) {
                rol_val = cpu->A;
            } else {
                rol_addr = get_addr(cpu, opc->mode);
                rol_val = cpu->memory[rol_addr];
            }

            uint8_t rol_old_c = check_flag(cpu, FLAG_C);
            
            set_flag_bit(cpu, rol_val & (1 << 7), FLAG_C);

            rol_val = (rol_val << 1) | rol_old_c;
            
            set_flag_bit(cpu, rol_val == 0, FLAG_Z);
            set_flag_bit(cpu, rol_val & (1 << 7), FLAG_N);
            
            if (opc->mode == ACCUMULATOR) cpu->A = rol_val;
            else cpu->memory[rol_addr] = rol_val;
            break;

        case ROR:
            // printf("ROR\n");

            uint8_t ror_val;
            uint16_t ror_addr;

            if (opc->mode == ACCUMULATOR) {
                ror_val = cpu->A;
            } else {
                ror_addr = get_addr(cpu, opc->mode);
                ror_val = cpu->memory[ror_addr];
            }

            uint8_t ror_old_c = check_flag(cpu, FLAG_C);
            
            set_flag_bit(cpu, ror_val & 1, FLAG_C);

            ror_val = (ror_val >> 1) | (ror_old_c << 7);
            
            set_flag_bit(cpu, ror_val == 0, FLAG_Z);
            set_flag_bit(cpu, ror_val & (1 << 7), FLAG_N);
            
            if (opc->mode == ACCUMULATOR) cpu->A = ror_val;
            else cpu->memory[ror_addr] = ror_val;
            break;

        case RTI:
            // printf("RTI\n");
            cpu->SP++;
            cpu->P = (cpu->memory[0x0100 + cpu->SP] & 0xCF) | 0x20;
            
            cpu->SP++;
            uint16_t rti_low = cpu->memory[0x0100 + cpu->SP];

            cpu->SP++;
            uint16_t rti_high = cpu->memory[0x0100 + cpu->SP] << 8;

            // cpu->P = rti_p;
            cpu->PC = rti_low + rti_high - 1;
            break;

        case RTS:
            // printf("RTS\n");

            cpu->SP++;
            uint16_t rts_low = (uint16_t)cpu->memory[0x0100 + cpu->SP];
            
            cpu->SP++;
            uint16_t rts_high = (uint16_t)cpu->memory[0x0100 + cpu->SP] << 8;

            cpu->PC = rts_low + rts_high + 1;

            incr_pc = false;
            break;

        case SBC:
            // printf("SBC\n");

            uint8_t sbc_val = cpu->memory[get_addr(cpu, opc->mode)];
            uint8_t sbc_carry = check_flag(cpu, FLAG_C);

            uint16_t sbc_res = cpu->A + (uint8_t)~sbc_val + sbc_carry;

            set_flag_bit(cpu, sbc_res > 0xFF, FLAG_C);

            set_flag_bit(
                cpu,
                (cpu->A ^ sbc_val) & (cpu->A ^ sbc_res) & 0x80,
                FLAG_V
            );

            cpu->A = (uint8_t)sbc_res;

            update_zn(cpu, cpu->A);
            break;

        case SEC:
            // printf("SEC\n");

            set_flag_bit(cpu, 1, FLAG_C);
            break;

        case SED:
            // printf("SED\n");

            set_flag_bit(cpu, 1, FLAG_D);
            break;

        case SEI:
            // printf("SEI\n");

            set_flag_bit(cpu, 1, FLAG_I);
            break;

        case STA:
            // printf("STA\n");

            write8(cpu, cpu->A, get_addr(cpu, opc->mode));
            break;

        case STX:
            // printf("STX\n");

            write8(cpu, cpu->X, get_addr(cpu, opc->mode));
            break;

        case STY:
            // printf("STY\n");

            write8(cpu, cpu->Y, get_addr(cpu, opc->mode));
            break;

        case TAX:
            // printf("TAX\n");
            cpu->X = cpu->A;
            update_zn(cpu, cpu->X);
            break;

        case TAY:
            // printf("TAY\n");
            cpu->Y = cpu->A;
            update_zn(cpu, cpu->Y);
            break;

        case TSX:
            // printf("TSX\n");
            cpu->X = cpu->SP;
            update_zn(cpu, cpu->X);
            break;

        case TXA:
            // printf("TXA\n");
            cpu->A = cpu->X;
            update_zn(cpu, cpu->A);
            break;

        case TXS:
            // printf("TXS\n");
            cpu->SP = cpu->X;
            break;

        case TYA:
            // printf("TYA\n");
            cpu->A = cpu->Y;
            update_zn(cpu, cpu->A);
            break;

        default:
            break;
    }

    if (incr_pc) cpu->PC += mode_length[opc->mode];
}

void cpu_status(CPU *cpu, int *a, int *x, int *y, int *pc, int *sp, int *flags) {
    *a = cpu->A;
    *x = cpu->X;
    *y = cpu->Y;
    *pc = cpu->PC;
    *sp = cpu->SP;
    *flags = cpu->P;
}

void cpu_free(CPU *cpu) {
    free(cpu->memory);
    free(cpu);
}
