#include <stdlib.h>
#include <stdint.h>

struct ram {
    uint8_t tab[4096]; 
};

struct ram* init_ram();
int destroy_ram(struct ram * tRam );
int write_ram(struct ram * tRam,int adresse,uint8_t valeur);
uint8_t read_ram(struct ram * tRam,int adresse);
struct ram* ouvrir_rom(char * path, struct ram * tRam);
int lire_rom(struct ram * tRom);


    
    
    
    
    