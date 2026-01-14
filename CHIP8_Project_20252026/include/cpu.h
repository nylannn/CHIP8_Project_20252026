#ifndef CPU_HEADER
#define CPU_HEADER

#include <stdint.h>

#include "misc/error.h"
#include "ram.h"
#include "display/display.h"
#include "keyboard/keyboard.h"
#include "speaker/speaker.h"

struct Cpu
{
        uint8_t Vx[16];
        uint16_t I;
        uint16_t PC;
        uint16_t stack[16];
        uint16_t SP;
        
        uint8_t ST;
        uint8_t DT;

        struct Ram * ram;
        struct Display * display;
        struct Keyboard * keyboard;
};

int cpu_init(struct Cpu * cpu, struct Ram *memoire, struct Display *display, struct Keyboard * keyboard);

int cpu_fetch_decode_execute(struct Cpu *cpu);

#endif