#include "include/ram.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static int ram_check_address(const struct Ram *ram, uint16_t address)
{
    if (!ram || !ram -> data)
    {
        errcode = SEGFAULT; // RAM non initialisée
        return 1;
    }
    if (address >= RAM_SIZE)
    {
        errcode = RANGE; // adresse hors des bornes
        return 1;
    }
    return 0;
}

int ram_init(struct Ram *ram)
{
    if (!ram)
    {
        errcode = BADARG; // mauvais argument ou argument invalide
        return 1;
    }
    
    ram->data = malloc (sizeof (uint8_t) * RAM_SIZE);
    if (!ram->data)
    {
        errcode = MALLOC; // probleme d'initialisation
        return 1;
    }
    
    for (int i = 0; i < RAM_SIZE; i++)
    {
        ram->data [i] = 0;
    }
    
    return 0;
    
}

void ram_delete (struct Ram *ram)
{
    if (!ram) return;
    free (ram->data);
    ram->data = NULL;
}

int ram_read (const struct Ram * ram, uint16_t address, uint8_t * value)
{
    if (!value)
    {
        errcode = BADARG;
        return 1;
    }
    if (ram_check_address(ram, address))
    {
        return 1;
    }
    
    *value = ram->data[address];
    return 0;
}

int ram_write (struct Ram * ram, uint16_t address, uint8_t value)
{
    if (ram_check_address(ram, address))
    {
        return 1;
    }
    
    ram->data[address] = value;
    return 0;
}

int ram_load (struct Ram * ram, const char * filename, uint16_t start_addr)
{
    if (!ram || !ram->data || !filename)
    {
        errcode = BADARG;
        return 1;
    }
    
    FILE * file = fopen(filename, "rb");
    if (!file)
    {
        errcode = PERM; // problème d’ouverture ou permissions
        return 1;
    }

    uint16_t index = 0;
    int res = 2; // lecture de 2 octets
    
    while (res == 2)
    {
        uint8_t parts[2];
        res = fread(parts, sizeof(uint8_t), 2 , file);
        
        if (res == 0) {break;}
        if (res == 1)
        {
            if (start_addr + index > RAM_SIZE - 1)
            {
                fclose (file);
                errcode = RANGE; // depasse la memoire
                return 1;
            }
            if (ram_write(ram, start_addr + index, parts[0]))
            {
                fclose (file);
                return 1;
            }
            break;
        }
        
        if (start_addr + index + 1 > RAM_SIZE - 1)
        {
                fclose (file);
                errcode = RANGE; // depasse la memoire
                return 1;
        }
        
        if (ram_write (ram, start_addr + index, parts[0]) || ram_write(ram, start_addr + index + 1, parts[1]))
        {
            fclose (file);
            return 1;
        }
        
        index += 2;
    }
    
    fclose (file);
    return 0;
}
