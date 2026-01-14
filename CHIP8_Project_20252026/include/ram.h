#ifndef RAM_HEADER
#define RAM_HEADER

#include <stdint.h>
#include "misc/error.h"

#define RAM_SIZE 4096
#define RAM_PROGRAM_START 0x200

struct Ram {
    uint8_t * data;
};

int ram_init (struct Ram *ram);
void ram_delete (struct Ram *ram);

int ram_read (const struct Ram * ram, uint16_t address, uint8_t * value);
int ram_write (struct Ram * ram, uint16_t address, uint8_t value);
int ram_load (struct Ram * ram, const char * filename, uint16_t start_addr);


#endif