#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include "BOARD.h"

#define PART_1 0 //change PART_1 to 1 if WANT to run part 1, else to run part 2 make PART_1 0

void part_1(void);
void part_2(int delay);
void NOP_delay_5ms(int NOPS);
void LED_on(int bit);
void LED_off(int bit);

void part_1(void){
    //each button corresponds with its LED
    if(PORTFbits.RF1 == 1){ //button 1,, used port because port is for comparison and LAT is for writing/reading
            LATEbits.LATE0 = 1; //set E0 to high if button 1 is pressed, so it will light up the LED
        }
        else {
            LATEbits.LATE0 = 0;
        }
        if(PORTDbits.RD5 == 1){ //for button 2 will light up the second rightmost LED
            LATEbits.LATE1 = 1;
        }
        else {
            LATEbits.LATE1 = 0;
        }
        if(PORTDbits.RD6 == 1){ //for button 3
            LATEbits.LATE2 = 1;
        }
        else {
            LATEbits.LATE2 = 0;
        }
        if(PORTDbits.RD7 == 1){ //for button 4
            LATEbits.LATE3 = 1;
        }
        else {
            LATEbits.LATE3 = 0;
        }
}

void NOP_delay_5ms(int NOPS){
    //NOP (no operation) is counted for a cycle so the more NOPS the longer the delay will be
    for(int i = 0; i < NOPS; i++){
        asm("nop");
    }
}

void LED_on(int bit){
    //this function is made so my life is easier
    //the intention of this function is so that LED_on(bit) will turn on the corresponding LED in the number and keep it on
    switch(bit){
        case 0:
            LATEbits.LATE0 = 1;
            break;
        case 1:
            LATEbits.LATE1 = 1;
            break;
        case 2:
            LATEbits.LATE2 = 1;
            break;
        case 3:
            LATEbits.LATE3 = 1;
            break;
        case 4:
            LATEbits.LATE4 = 1;
            break;
        case 5:
            LATEbits.LATE5 = 1;
            break;
        case 6:
            LATEbits.LATE6 = 1;
            break;
        case 7:
            LATEbits.LATE7 = 1;
            break;
    }
}

void LED_off(int bit){
    //this function is also to make my life easier
    //LED_off(bit) will turn off that number LED and keep it off
    switch(bit){
        case 0:
            LATEbits.LATE0 = 0;
            break;
        case 1:
            LATEbits.LATE1 = 0;
            break;
        case 2:
            LATEbits.LATE2 = 0;
            break;
        case 3:
            LATEbits.LATE3 = 0;
            break;
        case 4:
            LATEbits.LATE4 = 0;
            break;
        case 5:
            LATEbits.LATE5 = 0;
            break;
        case 6:
            LATEbits.LATE6 = 0;
            break;
        case 7:
            LATEbits.LATE7 = 0;
            break;
    }
}

void part_2(int delay){
    //counting up
    
    static int current = 0; //the current number we are trying to display in binary. static because we want to keep this number still outside of loops unless explicitly overwritten

    while (1)
    {
        if((PORTFbits.RF1 | PORTDbits.RD5 | PORTDbits.RD6 | PORTDbits.RD7) == 1){ //if any of the button states return an active high it means it is pressed therefore, count will reset back to 0
            current = 0;
        }
        for(int i = 0; i < 8; i++){ //8 iterations because 8 bit value
            if((current >> i) & 1){
                //every time a binary value >> the rightmost will change for example 0100 will take >> 2 to get the 1 to be the rightmost bit
                //once 1 is in the rightmost bit, so after >> 2, it will now be 0001 and to see if that bit is on or off & it with a 00000001
                //it will display a high one, which means the LED 2 should be on so to track that use the i which will iterate through all 8 bits
                //each shift represents the current LED we are on, which will turn on if that bit is a 1 and off else
                
                LED_on(i);
            }
            else{
                LED_off(i);
            }
        }
        NOP_delay_5ms(delay);
        current++; //increment count so that each binary value is being represented unless told otherwise
    }
    
}

int main(void){
    BOARD_Init();
    
    //TRIS: 1=input, 0=output
    TRISE = 0; //makes all RE (Register E) pints outputs. Want E to be all outputs because E's are LEDs, which are outputs
    LATECLR = 0xFF; //this ensures that there is no LED still on from the last time the project ran. 0xFF because rightmost 8 pints control LEDS
//    LATEbits.LATE7 = 1;
    
//    while(1){
//        part_1();
        
//        testing delays
//        int delay_val = 100000;
//        LED_on(6);
//        NOP_delay_5ms(delay_val);
//        LED_off(6);
//        NOP_delay_5ms(delay_val);
//        LED_on(7);
//        NOP_delay_5ms(delay_val);
//        LED_off(7);
//        NOP_delay_5ms(delay_val);
        
        //5000 is 5ms delay
//        int five_ms = 5000;
//        part_2(five_ms * 50);
//  }
    
    //if PART_1 is 1, part_1 will be ran
    //else if PART_1 is 0, part_2 will be ran
#if PART_1
    while(1){
        part_1();
    }
#else
    int five_ms = 5000;
    part_2(five_ms * 50);
#endif
    
}