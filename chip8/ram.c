#include "include/ram.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include "lib/misc/debug.h"
#define RAMSIZE 4096
#define ADRESSEDEPART 0x200

struct ram* init_ram(){
    struct ram * tRam =malloc(sizeof(struct ram));
    //printf("%d",sizeof(*tRam));
    for(int i=0;i<=RAMSIZE;i++){
        
            tRam->tab[i]=0;
        }
    tRam->tab[0]=0xF0;
    tRam->tab[1]=0x90;
    tRam->tab[2]=0x90;
    tRam->tab[3]=0x90;
    tRam->tab[4]=0xF0;
    
    tRam->tab[5]=0x20;
    tRam->tab[6]=0x60;
    tRam->tab[7]=0x20;
    tRam->tab[8]=0x20;
    tRam->tab[9]=0x70;
    
    tRam->tab[10]=0xF0;
    tRam->tab[11]=0x10;
    tRam->tab[12]=0xF0;
    tRam->tab[13]=0x80;
    tRam->tab[14]=0xF0;
    
    tRam->tab[15]=0xF0;
    tRam->tab[16]=0x10;
    tRam->tab[17]=0xF0;
    tRam->tab[18]=0x10;
    tRam->tab[19]=0xF0;

    tRam->tab[20]=0x90;
    tRam->tab[21]=0x90;
    tRam->tab[22]=0xF0;
    tRam->tab[23]=0x10;
    tRam->tab[24]=0x10;

    tRam->tab[25]=0xF0;
    tRam->tab[26]=0x80;
    tRam->tab[27]=0xF0;
    tRam->tab[28]=0x10;
    tRam->tab[29]=0xF0;

    tRam->tab[30]=0xF0;
    tRam->tab[31]=0x80;
    tRam->tab[32]=0xF0;
    tRam->tab[33]=0x90;
    tRam->tab[34]=0xF0;

    tRam->tab[35]=0xF0;
    tRam->tab[36]=0x10;
    tRam->tab[37]=0x20;
    tRam->tab[38]=0x40;
    tRam->tab[39]=0x40;

    tRam->tab[40]=0xF0;
    tRam->tab[41]=0x90;
    tRam->tab[42]=0xF0;
    tRam->tab[43]=0x90;
    tRam->tab[44]=0xF0;

    tRam->tab[45]=0xF0;
    tRam->tab[46]=0x90;
    tRam->tab[47]=0xF0;
    tRam->tab[48]=0x10;
    tRam->tab[49]=0xF0;

    tRam->tab[50]=0xF0;
    tRam->tab[51]=0x90;
    tRam->tab[52]=0xF0;
    tRam->tab[53]=0x90;
    tRam->tab[54]=0x90;

    tRam->tab[55]=0xE0;
    tRam->tab[56]=0x90;
    tRam->tab[57]=0xE0;
    tRam->tab[58]=0x90;
    tRam->tab[59]=0xE0;

    tRam->tab[60]=0xF0;
    tRam->tab[61]=0x80;
    tRam->tab[62]=0x80;
    tRam->tab[63]=0x80;
    tRam->tab[64]=0xF0;

    tRam->tab[65]=0xE0;
    tRam->tab[66]=0x90;
    tRam->tab[67]=0x90;
    tRam->tab[68]=0x90;
    tRam->tab[69]=0xE0;

    tRam->tab[70]=0xF0;
    tRam->tab[71]=0x80;
    tRam->tab[72]=0xF0;
    tRam->tab[73]=0x80;
    tRam->tab[74]=0xF0;
    
    tRam->tab[75]=0xF0;
    tRam->tab[76]=0x80;
    tRam->tab[77]=0xF0;
    tRam->tab[78]=0x80;
    tRam->tab[79]=0x80;
    return tRam;
    }
int destroy_ram(struct ram * tRam ){
    free(tRam);
    return 0;
    }
uint8_t read_ram(struct ram * tRam,int adresse){
    return tRam->tab[adresse];
        
    }
int write_ram(struct ram * tRam,int adresse,uint8_t valeur){
     tRam->tab[adresse]=valeur;
    return 0;
    }
    
struct ram * ouvrir_rom(char * path, struct ram * tRam){
    FILE * rom = fopen(path,"rb");
    if (!rom) {
    perror("Erreur lors de l'ouverture de la ROM");
    return NULL;
    }
    uint8_t octet;
    uint16_t adresse=ADRESSEDEPART;
    printf("%s \n",path);
   // size_t fread(void * buffer, size_t size, size_t count, FILE * stream);
    while (fread(&octet,1, 1, rom)!=0){
            write_ram(tRam,adresse++,octet);
    }
    fclose(rom);
    return tRam;
}
int lire_rom(struct ram * tRom){
    for(uint16_t i=0x200;i<=RAMSIZE;i+=2){
        uint8_t rom1 = read_ram(tRom,i);
        uint8_t rom2=read_ram(tRom,i+1);
        uint16_t romInstruction = (rom1 << 8) | rom2;
        if(romInstruction){
            printf("%s \n",instruction_as_str(romInstruction));
        }
    }
    return 0;
}