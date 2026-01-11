#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "lib/display/display.h"
#include "lib/display/sprite.h"
#include "./include/ram.h"
#include "./include/processor.h"
#include "lib/keyboard/keyboard.h"
#include "lib/speaker/speaker.h"


int main(int argc, char **argv)
{
    struct Display ecran;
    struct Keyboard clavier;
    struct ram* ramTest = init_ram();
    struct Speaker speaker;
    Keyboard_init(&clavier);
    Display_init(&ecran, 10);
    Speaker_init(&speaker);
    //struct ram * rom =ouvrir_rom("chip8/rom.ch8",ramTest);
    //struct ram * rom =ouvrir_rom("chip8/pong.ch8",ramTest); //jeu

    //struct ram * rom =ouvrir_rom("chip8/quirks.ch8",ramTest);
    //struct ram * rom =ouvrir_rom("chip8/rom3.ch8",ramTest);
    struct ram * rom =ouvrir_rom("chip8/clavier.ch8",ramTest);
    //struct ram * rom =ouvrir_rom("chip8/beep.ch8",ramTest);

    struct processor * processeur = init_processor(rom,&ecran,&clavier,&speaker);
    while (1) {
        int tempsDeux=SDL_GetTicks();
        fetch_decode_execute(processeur);
        if(tempsDeux-SDL_GetTicks()>=1000/60){
            if(processeur->ST >0) {
                processeur->ST--;
                Speaker_on(&speaker);
            }else{
                Speaker_off(&speaker);
            }
            if(processeur->DT >0) {
                processeur->DT--;
            }
        }
        Display_update(&ecran);
    }
    return 0;    
}


