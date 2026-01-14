/*
void go(void);

int main(void) {
    printf("Starting PolyChip8 example...\n");
    go();
    printf("Example finished.\n");
    return 0;
}*/

/*#include <stdio.h>
#include <stdint.h>

#include "include/ram.h"
#include "misc/error.h"
#include "misc/debug.h"

int main(void)
{
    struct Ram ram;

    // Initialisation de la RAM
    if (ram_init(&ram)) {
        fprintf(stderr, "ram_init error: %s\n", errorstr());
        return 1;
    }

    // Chemin vers le premier ROM de la Timendus test suite (splash screen)
    // Adapte le chemin à ton dossier réel
    const char *rom_path = "roms/4-flags.ch8";

    // Chargement de la ROM à partir de 0x200
    if (ram_load(&ram, rom_path, RAM_PROGRAM_START)) {
        fprintf(stderr, "ram_load error: %s\n", errorstr());
        ram_delete(&ram);
        return 1;
    }

    printf("Instructions du programme %s :\n", rom_path);

    // Lecture des instructions 16 bits et affichage avec instruction_as_str
    uint16_t addr = RAM_PROGRAM_START;

    while (addr + 1 < RAM_SIZE) {
        uint8_t hi, lo;

        if (ram_read(&ram, addr, &hi) ||
            ram_read(&ram, addr + 1, &lo)) {
            fprintf(stderr, "ram_read error at 0x%03X: %s\n",
                    addr, errorstr());
            break;
        }

        uint16_t opcode = ((uint16_t)hi << 8) | lo;

        // Option : s'arrêter sur 0x0000 (souvent fin / padding)
        if (opcode == 0x0000) {
            break;
        }

        const char *text = instruction_as_str(opcode);

        printf("0x%03X: 0x%04X  %s\n", addr, opcode, text);

        addr += 2;
    }

    ram_delete(&ram);
    return 0;
}*/

#include <stdio.h>
#include <stdint.h>
#include <SDL2/SDL.h>

#include "include/ram.h"
#include "include/cpu.h"
#include "display/display.h"
#include "keyboard/keyboard.h"
#include "misc/error.h"
#include "misc/debug.h"

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    struct Ram ram;
    struct Cpu cpu;
    struct Display display;
    struct Keyboard keyboard;

    if (ram_init(&ram))
    {
        fprintf(stderr, "ram_init error: %s\n", errorstr());
        return 1;
    }

    if (Display_init(&display, 10))
    {
        fprintf(stderr, "Display_init error: %s\n", errorstr());
        ram_delete(&ram);
        return 1;
    }
    
    if (Keyboard_init(&keyboard))
    {
        fprintf(stderr, "keyboard_init error: %s\n", errorstr());
        ram_delete(&ram);
        Display_destroy(&display);
        return 1;
    }

    const char *rom_path = "roms/6-keypad.ch8";

    if (ram_load(&ram, rom_path, RAM_PROGRAM_START))
    {
        fprintf(stderr, "ram_load error for '%s': %s\n", rom_path, errorstr());
        Display_destroy(&display);
        ram_delete(&ram);
        return 1;
    }
    if (cpu_init(&cpu, &ram, &display, &keyboard))
    {
        fprintf(stderr, "cpu_init error: %s\n", errorstr());
        Display_destroy(&display);
        ram_delete(&ram);
        return 1;
    }

    int running = 1;

    while (running)
    {
        // 1) Gérer les événements SDL (fermeture fenêtre, etc.)
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {      // clic sur la croix
                running = 0;
            }
        }

        // 2) Exécuter instructions CHIP-8
        for (int i = 0; i < 10; ++i) {
            if (cpu_fetch_decode_execute(&cpu)) {
                fprintf(stderr, "cpu_fetch_decode_execute error: %s\n", errorstr());
                running = 0;
                break;
            }
        }
        if (Display_update(&display)) {
            fprintf(stderr, "Display_update error: %s\n", errorstr());
            break;
        }
        SDL_Delay(5);
    }

    Keyboard_destroy(&keyboard);
    Display_destroy(&display);
    ram_delete(&ram);
    return 0;
}