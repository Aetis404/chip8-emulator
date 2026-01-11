#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

struct processor {
    uint8_t * Vx;
    uint16_t I;
    uint16_t PC;
    uint16_t stack[16];
    int sommet;
    uint8_t DT;
    uint8_t ST;  
    struct ram * tRam;
    struct Display * display;
    struct Keyboard * keyboard;
    struct Speaker * speaker;
    
};


void fetch_decode_execute( struct processor * tProcessor);
struct processor *  init_processor(struct ram * tRam, struct Display * display ,struct Keyboard * keyboard,struct Speaker * speaker) ;
void destroy_processor(struct processor * tProcessor);
