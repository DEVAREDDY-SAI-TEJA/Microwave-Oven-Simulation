#include <xc.h>
#include "clcd.h"
#include "micro_oven.h"
#include "matrix_keypad.h"


unsigned char min, sec;
extern unsigned char screen_flag;


void display_power_screen(void){
    for(unsigned char i=0; i<16; i++){
        clcd_putch(BAR, LINE1(i));//1,2,3,4,...15
        __delay_ms(100);
    }
    
    clcd_print("POWERING ON", LINE2(2));
    clcd_print("MICROWAVE OVEN", LINE3(1));
    
    for(unsigned char i=0; i<16; i++){
        clcd_putch(BAR, LINE4(i));//1,2,3,4,...15
        __delay_ms(100);
    }
    __delay_ms(1000);
}


void display_modes(void){
    clcd_print("1. MICRO", LINE1(2));
    clcd_print("2. GRILL", LINE2(2));
    clcd_print("3. CONVECTION", LINE3(2));
    clcd_print("4. START", LINE4(2));
}


void set_time(unsigned key, unsigned char reset_flag) {
    static unsigned char blink_pos = 0; 
    static unsigned char key_count = 0;
    static unsigned int delay = 0;
    static unsigned char display_blank = 0;

    if (reset_flag == MICRO_RESET_FLAG) {
        sec = 0;
        min = 0;
        key_count = 0;
        blink_pos = 0;
        clear_screen(); // Clear once when entering the mode
    }
    
    clcd_print("SET TIME <mm:ss>", LINE1(0));
    clcd_print("TIME:", LINE2(0));
    clcd_print(":", LINE2(7));
    clcd_print("*:CLEAR #:ENTER", LINE4(0));
    
    if (key != '*' && key != '#' && key != ALL_RELEASED) {
        if (key_count < 2) {
            sec = (sec % 10) * 10 + key;
            blink_pos = 0; 
        } else if (key_count < 4) {
            min = (min % 10) * 10 + key;
            blink_pos = 1;
        }
        key_count++;
    } else if (key == '*') {
        sec = 0;
        min = 0;
        key_count = 0;
    } else if (key == '#') {
        clear_screen(); 
        FAN = ON;
        TMR2ON = 1;
        screen_flag = DISPLAY_TIME;
        return; // EXIT IMMEDIATELY so the code below doesn't run
    }
        
    if (delay++ == 15) { // Adjusted blink speed
        delay = 0;
        display_blank = !display_blank;
    }

    if (display_blank) {         
        if (blink_pos == 0) {
            clcd_putch(' ', LINE2(8));
            clcd_putch(' ', LINE2(9));
        } else {
            clcd_putch(' ', LINE2(5));
            clcd_putch(' ', LINE2(6));
        }
    } else {
        clcd_putch(sec / 10 + '0', LINE2(8));
        clcd_putch(sec % 10 + '0', LINE2(9));
        clcd_putch(min / 10 + '0', LINE2(5));
        clcd_putch(min % 10 + '0', LINE2(6));
    }
}

void display_time(void) {
    // REMOVED clear_screen() from here to stop flickering
    
    clcd_print("TIME = ", LINE1(1));
    clcd_putch(min / 10 + '0', LINE1(8));
    clcd_putch(min % 10 + '0', LINE1(9));
    clcd_putch(':', LINE1(10)); 
    clcd_putch(sec / 10 + '0', LINE1(11));
    clcd_putch(sec % 10 + '0', LINE1(12));
    
    clcd_print("4.START/RESUME", LINE2(1));
    clcd_print("5.PAUSE       ", LINE3(1));
    clcd_print("6.STOP        ", LINE4(1));
    
    if (min == 0 && sec == 0) {
        TMR2ON = 0;
        FAN = OFF;
        clear_screen();
        clcd_print("   TIME UP!!    ", LINE2(0));
        clcd_print("ENJOY YOUR MEAL!", LINE3(0));
        
        // Buzzer on for 2 seconds
       
        PORTC = PORTC | 0x08; // Assuming Buzzer is on RC3
        __delay_ms(2000);
        PORTC = PORTC & ~0x08;
        
        
        clear_screen();
        screen_flag = MENU_SCREEN;
    }
}