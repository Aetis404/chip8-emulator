#include "./include/processor.h"
#include <stdint.h>
#include <stdio.h>
#include "./include/ram.h"
#include "lib/display/display.h"
#include "lib/display/sprite.h"
#include "lib/speaker/speaker.h"
#include "lib/misc/debug.h"
#include "lib/keyboard/keyboard.h"


struct processor *  init_processor(struct ram * tRam, struct Display *display,struct Keyboard * keyboard, struct Speaker * speaker) {
    struct  processor * tProcessor =malloc(sizeof(struct processor));
    if(!tProcessor){
        printf("malloc processor échoué");
        }
    tProcessor->PC=0x200;
    tProcessor->tRam=tRam;
    tProcessor->keyboard=keyboard;
    tProcessor->display=display;
    tProcessor->Vx=malloc(sizeof(uint8_t)*16);
    tProcessor->sommet=-1;
    tProcessor->speaker=speaker;
    for(int i=0;i<16;i++){
        tProcessor->Vx[i]=0;
        }
    return tProcessor;
    }
    
void destroy_processor(struct processor * tProcessor){
    free(tProcessor);
    }
void fetch_decode_execute( struct processor * tProcessor){
       // printf(" \n pc :%d",tProcessor->PC);
        uint8_t rom1 = read_ram(tProcessor->tRam,tProcessor->PC);
        uint8_t rom2=read_ram(tProcessor->tRam,tProcessor->PC+1);
        uint16_t instruction = (rom1 << 8) | rom2;
        tProcessor->PC+=2;
        uint16_t premOct=instruction  & 0xF000;
        uint16_t deuxOct=(instruction & 0x0F00) >> 8;
        uint16_t deuxDernierOct = instruction & 0x00FF;
        uint16_t troisOct = (instruction & 0x00F0) >> 4;
        uint16_t quatrOct = instruction & 0x000F;
        uint16_t troisDernierOct = instruction& 0x0FFF;
        if (instruction){
            switch(premOct){
            case 0x6000:
                tProcessor->Vx[deuxOct]=deuxDernierOct;
                break;
            case 0x0000:
                switch(instruction ){
                        case 0x00E0:
                            Display_CLS(tProcessor->display);
                            break;
                        case 0x00EE:
                            tProcessor->PC=tProcessor->stack[tProcessor->sommet];
                            tProcessor->sommet--;
                            break;                            
                        default://0xnnn
                            break;
                    }
                    break;
            case 0xA000:
                tProcessor->I=troisDernierOct;
               // printf(" \n I = %d   ",tProcessor->I);
                break;
            case 0xD000://bon
                struct Sprite sprite;
                Sprite_init(&sprite, quatrOct);
                for (int i = 0; i < quatrOct; i++) {
                    Sprite_add(&sprite, read_ram(tProcessor->tRam, tProcessor->I + i));
                }
                Display_DRW (tProcessor->display, &sprite, tProcessor->Vx[deuxOct]%64,tProcessor->Vx[troisOct]%32, &tProcessor->Vx[0xF]);
                Sprite_clear(&sprite);
                Display_update(tProcessor->display);
                Sprite_destroy(&sprite);
                break;
            case 0x1000:
                tProcessor->PC=troisDernierOct; 
                break;
            case 0x7000:
                tProcessor->Vx[deuxOct]+=deuxDernierOct;
                break;
            case 0x2000:
                tProcessor->sommet++;
                tProcessor->stack[tProcessor->sommet]=tProcessor->PC;
                tProcessor->PC=troisDernierOct; 
                break;
            case 0xB000:
                tProcessor->PC=troisDernierOct+ tProcessor->Vx[0];
                break;
            case 0xC000:
                tProcessor->Vx[deuxOct]= (rand() % 256) & deuxDernierOct;
                break;
            case 0x4000:
                 if (tProcessor->Vx[deuxOct] != deuxDernierOct){
                     tProcessor->PC +=2 ;
                 }
                break;
            case 0x3000:
                if(tProcessor->Vx[deuxOct]==deuxDernierOct){
                    tProcessor->PC+=2;
                    }
                break;
            case 0x5000:
                if(tProcessor->Vx[deuxOct]==tProcessor->Vx[troisOct]){
                    tProcessor->PC+=2;
                    }
                break;
            case 0x8000:
                switch(quatrOct){
                        case 0x0:
                            tProcessor->Vx[deuxOct]=tProcessor->Vx[troisOct];
                            break;
                        case 0x1:
                            tProcessor->Vx[deuxOct]=tProcessor->Vx[deuxOct] | tProcessor->Vx[troisOct];
                            tProcessor->Vx[0xF]=0;
                            break;
                        case 0x2:
                            tProcessor->Vx[deuxOct]=tProcessor->Vx[deuxOct] & tProcessor->Vx[troisOct];
                            tProcessor->Vx[0xF]=0;
                            break;
                        case 0x3:
                            tProcessor->Vx[deuxOct]=tProcessor->Vx[deuxOct] ^ tProcessor->Vx[troisOct];
                            tProcessor->Vx[0xF]=0;
                            break;
                        case 0x4:  
                            uint16_t somme = tProcessor->Vx[deuxOct] + tProcessor->Vx[troisOct];
                            tProcessor->Vx[deuxOct] = (uint8_t)somme ; 
                            if( somme>255){
                            tProcessor->Vx[0xF] =1; 
                            }else{
                                    tProcessor->Vx[0xF]=0;
                                
                            }
                            break;
                        case 0x5:  
                            int8_t diff = tProcessor->Vx[deuxOct] - tProcessor->Vx[troisOct];
                            tProcessor->Vx[deuxOct] = diff;
                            if( diff >= 0){
                                    tProcessor->Vx[0xF] =1; 
                            }else{
                                    tProcessor->Vx[0xF]=0;
                            }
                            break; 
                        case 0x7:  
                            uint8_t diffe = tProcessor->Vx[troisOct] - tProcessor->Vx[deuxOct];
                            tProcessor->Vx[deuxOct] = diffe;
                            if(tProcessor->Vx[troisOct] > tProcessor->Vx[deuxOct]){
                                tProcessor->Vx[0xF] =1;                        
                            }else{
                                tProcessor->Vx[0xF]=0;
                                }
                            break;
                        case 0x6:  
                            uint8_t tD = tProcessor->Vx[troisOct];
                            tProcessor->Vx[deuxOct] = tD >> 1;  
                            tProcessor->Vx[0xF] = tD & 0x01;                              
                            break;
                        case 0xE:  
                            uint8_t tT = tProcessor->Vx[troisOct];
                            tProcessor->Vx[deuxOct] = tT << 1;  
                            if(tT & 128){
                                tProcessor->Vx[0xF] =1;                        
                            }else{
                                tProcessor->Vx[0xF]=0;
                                }
                            break;                        
                }
                break;    
            case 0x9000: 
                    if(tProcessor->Vx[deuxOct] != tProcessor->Vx[troisOct]){
                        tProcessor->PC+=2;
                    }
                    break; 
            case 0xF000:
                switch(deuxDernierOct){
                    case 0x1E:
                        tProcessor->I+=tProcessor->Vx[deuxOct];
                        break;
                    case 0x33:
                        tProcessor->tRam->tab[tProcessor->I] = tProcessor->Vx[deuxOct] / 100;
                        tProcessor->tRam->tab[tProcessor->I + 1] =(tProcessor->Vx[deuxOct] / 10) % 10;
                        tProcessor->tRam->tab[tProcessor->I + 2] =tProcessor->Vx[deuxOct] % 10;
                        break; 
                    case 0x65:
                         for (uint8_t i = 0; i <= deuxOct ; i++){
                             tProcessor->Vx[i] = tProcessor->tRam->tab[tProcessor->I + i];
                         }
                         tProcessor->I+= deuxOct+ 1;
                         break;
                    case 0x55:
                         for (uint8_t i = 0; i <= deuxOct ; i++){
                             tProcessor->tRam->tab[tProcessor->I + i] = tProcessor->Vx[i];
                         }
                         tProcessor->I+=deuxOct +1;
                         break;
                    case 0x07:
                        tProcessor->Vx[deuxOct]=tProcessor->DT;
                        break;
                    case 0x0A:
                        //printf(" %x %s \n",instruction,instruction_as_str(instruction));
                        tProcessor->DT=0;
                        if(Keyboard_wait(tProcessor->keyboard,&tProcessor->Vx[deuxOct])==0){
                            }else{
                                printf("erreur keyboard wait");
                                }
                        break;
                    case 0x15:
                        tProcessor->DT=tProcessor->Vx[deuxOct];
                        break;
                    case 0x18:
                        tProcessor->ST=tProcessor->Vx[deuxOct];
                        break;
                    case 0x29:
                        tProcessor->I=tProcessor->Vx[deuxOct]*5;
                        break;
                    }
                break;
            case 0xE000:
                /*printf("deuxOct : %x \n ",deuxOct );
                for(int i=0;i<=16;i++){
                    printf("%x ",tProcessor->Vx[i]);
                }*/
                int state;
                Keyboard_get(tProcessor->keyboard,tProcessor->Vx[deuxOct],&state);
                //printf("ici<");
                switch(quatrOct){
                    case 0xE:
                        if(state==KEY_DOWN){
                            tProcessor->PC+=2;
                            }
                        break;
                    case 0x1:
                        if(state==KEY_UP){
                            tProcessor->PC+=2;
                            }
                        break;
                    }
                break;
            default:
                printf("instruction inconnu \n");
                break;
            }
            /*
             for(int i=0;i<=16;i++){
                printf("%x ",tProcessor->Vx[i]);
             }
            */
            //printf(" %s \n",instruction_as_str(instruction));
        }
}
    
