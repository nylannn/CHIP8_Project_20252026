#include "include/cpu.h"
#include "misc/debug.h"

int cpu_init(struct Cpu * cpu, struct Ram *ram, struct Display *display, struct Keyboard * keyboard)
{
    if (!cpu || !ram || !display || !keyboard)
    {
        errcode = BADARG;
        return 1;
    }
    
    /******************************Initialisation des registres******************************/
    for (int i = 0; i < 16; i++)
    {
        cpu->Vx[i] = 0;
        cpu->stack[i] = 0;
    } 
    
    cpu->I = 0;
    cpu->PC = RAM_PROGRAM_START;
    cpu->SP = 0;
    
    cpu->DT = 0;
    cpu->ST = 0;
    
    cpu->ram = ram;
    cpu->display = display;
    cpu->keyboard = keyboard;
    
    return 0;
}

static int cpu_fetch (struct Cpu * cpu, uint16_t *opcode)
{
    uint8_t high_byte = 0;
    uint8_t low_byte = 0;
    
    if (ram_read (cpu->ram, cpu->PC, &high_byte)) return 1;
    if (ram_read (cpu->ram, cpu->PC + 1, &low_byte)) return 1;
    
    * opcode = ((uint16_t)high_byte << 8) | low_byte;
    cpu->PC += 2;
    
    return 0;
}

int cpu_fetch_decode_execute(struct Cpu *cpu)
{
    if (!cpu || !cpu->ram || !cpu->display) {
        errcode = BADARG;
        return 1;
    }
    
    /******************************            fetch           ******************************/
    uint16_t opcode;
    if (cpu_fetch (cpu, &opcode)) return 1;
    
    uint16_t pc_before = cpu->PC;
    (void)pc_before;
    
    
    /******************************      decode + execute      ******************************/
    
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t n = (opcode & 0x000F);
    uint8_t kk = (opcode & 0x00FF);
    uint16_t nnn = (opcode & 0x0FFF);
    
    
    switch (opcode & 0xF000)
    {
        case 0x0000: 
            if (opcode == 0x00E0) // 00E0 - CLS : clear the display
            {
                if (Display_CLS(cpu->display)) return 1;
            }
            else if (opcode == 0x00EE) // 00EE - RET : Return from a subroutine
            {
                if (cpu->SP == 0)
                {
                errcode = STACK;
                return 1;
                }
                cpu->SP --;
                cpu->PC = cpu->stack[cpu->SP];
            }
            else
            {
                errcode = OPCODE;
                return 1;
            }
            break;
        
        case 0x1000: // 1nnn - JP nnn : Jump to location nnn
            cpu->PC = nnn;
            break;
            
        case 0x2000: // 2nnn - CALL nnn : Jump to location nnn
            if (cpu->SP >= 16)
            {
                errcode = STACK;
                return 1;
            }
            cpu->stack[cpu->SP] = cpu->PC;
            cpu->SP++;
            cpu->PC = nnn;
            break;
            
        case 0x3000: // 3xkk - SE Vx, kk : Skip next instruction if Vx = kk  
            if (cpu->Vx[x] == kk)
            {
                cpu->PC += 2;
            }
            break;
            
        case 0x4000: // 4xkk - SNE Vx, kk : Skip next instruction if Vx != kk  
            if (cpu->Vx[x] != kk)
            {
                cpu->PC += 2;
            }
            break;
            
        case 0x5000: // 5xy0 - SE Vx, Vy : Skip next instruction if Vx = Vy  
            if ((opcode & 0x000F) == 0x0)
            {
                if (cpu->Vx[x] == cpu->Vx[y])
                {
                cpu->PC += 2;
                }
            }
            else
            {
                errcode = OPCODE;
                return 1;
            }
            break;
        
        case 0x6000:     // 6xkk - LD Vx, kk : Set Vx = kk
            cpu->Vx[x] = kk;
            break;

        case 0x7000:     // 7xkk - ADD Vx, kk : Set Vx = Vx + kk
            cpu->Vx[x] = cpu->Vx[x] + kk;
            break;
            
        case 0x8000:
            switch (opcode & 0x000F)
            {
                case 0x0: // 8xy0 - LD Vx, Vy : Set Vx = Vy.
                    cpu->Vx[x] = cpu->Vx[y];
                    break;
                    
                case 0x1: //8xy1 - OR Vx, Vy : Set Vx = Vx OR Vy
                    cpu->Vx[x] |= cpu->Vx[y];
                    cpu->Vx[0xF] = 0;
                    break;
                    
                case 0x2: //AND Vx, Vy : Set Vx = Vx AND Vy
                    cpu->Vx[x] &= cpu->Vx[y];
                    cpu->Vx[0xF] = 0;
                    break;
                    
                case 0x3: //8xy3 - XOR Vx, Vy : Set Vx = Vx XOR Vy
                    cpu->Vx[x] ^= cpu->Vx[y];
                    cpu->Vx[0xF] = 0;
                    break;
                    
                case 0x4: //8xy4 - ADD Vx, Vy : Set Vx = Vx + Vy, set VF = carry
                    if (cpu->Vx[x] + cpu->Vx[y] > 0xFF)
                    {
                        cpu->Vx[x] = (cpu->Vx[x] + cpu->Vx[y]) & 0xFF;
                        cpu->Vx[0xF] = 1;
                    }
                    else
                    {
                        cpu->Vx[x] = (cpu->Vx[x] + cpu->Vx[y]) & 0xFF;
                        cpu->Vx[0xF] = 0;
                    }
                    break;
                    
                case 0x5: //8xy5 - SUB Vx, Vy : Set Vx = Vx - Vy, set VF = NOT borrow
                    if (cpu->Vx[x] >= cpu->Vx[y])
                    {
                        cpu->Vx[x] = (cpu->Vx[x] - cpu->Vx[y]) & 0xFF;
                        cpu->Vx[0xF] = 1;
                    }
                    else
                    {
                        cpu->Vx[x] = (cpu->Vx[x] - cpu->Vx[y]) & 0xFF;
                        cpu->Vx[0xF] = 0;
                    }
                    break;
                    
                case 0x6: //8xy6 - SHR Vx {, Vy} : Set Vx = Vx SHR 1
                    uint8_t old = cpu->Vx[y];
                    cpu->Vx[x] = cpu->Vx[x] >> 1;
                    cpu->Vx[0xF] = old & 0x1;
                    break;
                    
                case 0x7: //8xy7 - SUBN Vx, Vy : Set Vx = Vy - Vx, set VF = NOT borrow
                    if (cpu->Vx[y] >= cpu->Vx[x])
                    {
                        cpu->Vx[x] = (cpu->Vx[y] - cpu->Vx[x]) & 0xFF;
                        cpu->Vx[0xF] = 1;
                    }
                    else
                    {
                        cpu->Vx[x] = (cpu->Vx[y] - cpu->Vx[x]) & 0xFF;
                        cpu->Vx[0xF] = 0;
                    }
                    break;
                    
                case 0xE: //8xyE - SHL Vx {, Vy} : Set Vx = Vx SHL 1
                    uint8_t old_y = cpu->Vx[y];
                    cpu->Vx[x] = cpu->Vx[x] << 1;
                    cpu->Vx[0xF] = (old_y & 0x80) >> 7;
                    break;
                    
                default:
                    errcode = OPCODE;
                    return 1;   
            }
            break;
            
        case 0x9000: //9xy0 - SNE Vx, Vy : Skip next instruction if Vx != Vy.
            if ((opcode & 0x000F) == 0x0)
            {
                if (cpu->Vx[x] != cpu->Vx[y])
                {
                cpu->PC += 2;
                }
            }
            else
            {
                errcode = OPCODE;
                return 1;
            }
            break;
            
        case 0xA000: //Annn - LD I, nnn : Set I = nnn
            cpu->I = nnn;
            break;
            
        case 0xB000: //Bnnn - JP V0, nnn : Jump to location nnn + V0
            cpu->PC = nnn + cpu->Vx[0];
            break;
            
        case 0xC000: //Cxkk - RND Vx, byte : Set Vx = random byte AND kk.
            uint8_t random = (uint8_t)(rand() & 0xFF);
            cpu->Vx[x] = random & kk;
            break;
            
        case 0xD000: //Dxyn - DRW Vx, Vy, n : Display n-byte sprite starting at memory location I at (Vx, Vy), set VF = collision.
            struct Sprite sprite;
            cpu->Vx[0xF] = 0;
            
            if (Sprite_init(&sprite, n)) return 1;

            for (int i = 0; i < n; i++) {
                uint8_t collision = 0;
                if (ram_read(cpu->ram, cpu->I + i, &collision))
                {
                    // erreur RAM
                    Sprite_destroy(&sprite);
                    return 1;
                }
                if (Sprite_add(&sprite, collision))
                {
                    Sprite_destroy(&sprite);
                    return 1;
                }
            }

            if (Display_DRW(cpu->display, &sprite, cpu->Vx[x], cpu->Vx[y], &cpu->Vx[0xF])) {
                // erreur affichage
                Sprite_destroy(&sprite);
                return 1;
            }

            Sprite_destroy(&sprite);
            break;
            
        case 0xE000:
            int key_state = KEY_UP;
            
            if (Keyboard_get(cpu->keyboard, cpu->Vx[x], &key_state)) 
            {
                return 1;
            }
        
            switch (kk)
            {
                case 0x9E: //Ex9E - SKP Vx : Skip next instruction if key with the value of Vx is pressed. //DOWN
                    if (key_state == KEY_DOWN)
                    {
                        cpu->PC += 2;
                    }
                    break;
                    
                case 0xA1: //ExA1 - SKNP Vx : Skip next instruction if key with the value of Vx is not pressed. //UP
                    if (key_state == KEY_UP)
                    {
                        cpu->PC += 2;
                    }
                    break;
                    
                default:
                    errcode = OPCODE;
                    return 1;
            }
            break;
            
        case 0xF000:
            switch (kk)
            {
                case 0x07: //Fx07 - LD Vx, DT : Set Vx = delay timer value.
                    cpu->Vx[x] = cpu->DT;
                    break;
                
                case 0x0A: //Fx0A - LD Vx, K : Wait for a key press, store the value of the key in Vx.
                    uint8_t keyboard_pressed;
                    if (Keyboard_wait (cpu->keyboard, &keyboard_pressed) == 0)
                    {
                        cpu->Vx[x] = keyboard_pressed;
                    }
                    else
                    {
                        return 1;
                    }
                    break;
                    
                case 0x15: // Fx15 - LD DT, Vx : Set delay timer = Vx.
                    cpu->DT = cpu->Vx[x];
                    break;
                
                case 0x18: // Fx18 - LD ST, Vx : Set sound timer = Vx.
                    cpu->ST = cpu->Vx[x];
                    break;
                    
                case 0x1E: // Fx1E - ADD I, Vx : Set I = I + Vx.
                    cpu->I += cpu->Vx[x];
                    break;
                    
                case 0x29: // Fx29 - LD F, Vx : Set I = location of sprite for digit Vx.
                    cpu->I = 0x000 + 5 * (cpu->Vx[x] & 0x0F);
                    break;
                    
                case 0x33: //Fx33 - LD B, Vx : Store BCD representation of Vx in memory locations I, I+1, and I+2.
                    uint8_t value    = cpu->Vx[x];
                    uint8_t hundreds = value / 100;             // first digits
                    uint8_t tens     = (value / 10) % 10;       // second digits
                    uint8_t ones     = value % 10;              // third digits

                    if (ram_write(cpu->ram, cpu->I, hundreds) || ram_write(cpu->ram, cpu->I + 1, tens) || ram_write(cpu->ram, cpu->I + 2, ones))
                    {
                        return 1;
                    }
                    break;
                
                case 0x55: // LD [I], V0..Vx
                    for (uint8_t i = 0; i <= x; ++i)
                    {
                        if (ram_write(cpu->ram, cpu->I + i, cpu->Vx[i]))
                            return 1;
                    }
                    break;

                case 0x65: // LD V0..Vx, [I]
                    for (uint8_t i = 0; i <= x; ++i)
                    {
                        if (ram_read(cpu->ram, cpu->I + i, &cpu->Vx[i]))
                            return 1;
                    }
                    break;

                default:
                    errcode = OPCODE;
                    return 1;
                    
            }
            break;
    }
    
    return 0;
}