#include <xc.h>
#include "clcd.h"
#include "micro_oven.h"
#include "matrix_keypad.h"


unsigned char min, sec;
unsigned int temp;
extern unsigned char screen_flag;
extern unsigned char reset_flag;
unsigned char pre_heat;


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


void set_time(unsigned key, unsigned char reset_flag){
    static unsigned char blink_pos =0; //
    static unsigned char key_count=0;
    static unsigned char delay, display_blank;
    if (reset_flag == RESET_FLAG){
        sec =0;
        min = 0;
        key = 0;
        key_count = 0;
        blink_pos = 0; 
    }
    
    clcd_print("SET TIME <mm:ss>", LINE1(0));
    clcd_print("TIME:",LINE2(0));
    clcd_print(":",LINE2(7));
    
    
    clcd_print("*:CLEAR #:ENTER", LINE4(0));
    
    
    //read the time  from the keypad, set time 
    //key = * # 0123456789 and all released
    
    if(key != '*' && key != '#' && key != ALL_RELEASED){
        key_count++;
        if(key_count <= 3)
        {
            sec= sec*10+key;
            blink_pos = 0; // update blink position
        }
        else if(key_count <= 5){
            min = min * 10 + key;
            blink_pos = 1;
        }
    }
    
    
    // * clear time # start cocking with the time
    else if ( key == '*'){
        if(blink_pos == 0){
            sec = 0;
            key_count = 0;
        }
        else if (blink_pos == 1){
            min = 0;
            key_count =2;
        }
    }
    else if(key == '#'){
        clear_screen();
        // turn on fan
        FAN = ON;
        // run timer
        TMR2ON = 1;
        // change the screen to display time
        screen_flag = DISPLAY_TIME;
        
    }
       
       
    if(delay++ == 5){
        delay = 0;
                display_blank = !display_blank;
    }
    //display min and sec editable 
    if(display_blank){         
        if(blink_pos ==0){
            clcd_putch(' ',LINE2(8));
            clcd_putch(' ',LINE2(9));
            
    }
        else{
            clcd_putch(' ',LINE2(5));
            clcd_putch(' ',LINE2(6));
            
        }
    }
    else{
        clcd_putch(sec/ 10 + '0', LINE2(8));
        clcd_putch(sec% 10 + '0', LINE2(9));
        
        clcd_putch(min/ 10 + '0', LINE2(5));
        clcd_putch(min% 10 + '0', LINE2(6));
    }
}


void set_temp(unsigned char key, unsigned char reset_flag){
    static unsigned char key_count=0;
    static unsigned char delay, display_blank, blink_pos;
    if (reset_flag == RESET_FLAG){
        temp = 0;
        key = 0;
        key_count = 0;
        blink_pos = 0; 
    }
    if(delay++ == 5){
        delay = 0;
        display_blank = !display_blank;
    }
    
    clcd_print("SET Temp <*C>", LINE1(0));
    clcd_print("TEMP:",LINE2(0));       
    clcd_print("*:CLEAR #:ENTER", LINE4(0));
    
    
    if(key != '*' && key != '#' && key != ALL_RELEASED){
        key_count++;
        if(key_count <= 4)
        {
            temp= temp*10+key;
        }
                       
    }
    
        // * clear time # start cocking with the time
    else if ( key == '*'){
        temp =0;
        key_count=0;
        }
        
    
    else if(key == '#'){
        if(temp>180){
            temp = 180;
        }
        clear_screen();
       //pre heating
        pre_heat = 60;
        TMR2ON = 1;
        clcd_print("Pre-Heating",LINE1(3));
        clcd_print("Time Remain:",LINE3(0));
        clcd_putch('s', LINE3(15));

        while(pre_heat){
            //clcd_putch(pre_heat / 100 + '0', LINE3(12));
            clcd_putch((pre_heat /10)% 10 + '0', LINE3(13));
            clcd_putch((pre_heat % 10) + '0', LINE3(14));
            
        }
        TMR2ON = 0;
        clear_screen();
        screen_flag = MICRO_MODE;
    }
    
    
    if(display_blank){
        clcd_putch(' ',LINE2(7));
        clcd_putch(' ',LINE2(8));
        clcd_putch(' ',LINE2(9));
    }
    else{
        clcd_putch(temp/ 100 + '0', LINE2(7));
        clcd_putch((temp/10)% 10 + '0', LINE2(8));
        clcd_putch((temp% 10) + '0', LINE2(9));
        
    }
    
    
}



void display_time(void){
    
    clcd_print("TIME = ", LINE1(1));
    clcd_putch(min/ 10 + '0', LINE1(8));
    clcd_putch(min% 10 + '0', LINE1(9));
    
    clcd_print(":",LINE1(10));
    
    clcd_putch(sec/ 10 + '0', LINE1(11));
    clcd_putch(sec% 10 + '0', LINE1(12));
    
    clcd_print("4.START/RESUME", LINE2(1));
    clcd_print("5.PAUSE       ", LINE3(1));
    clcd_print("6.STOP        ", LINE4(1));
    
    if (min == 0 && sec ==0){
        
        TMR2ON = 0;
        FAN =OFF;
        clear_screen();
        clcd_print("    TIME UP!    ", LINE1(0));
        clcd_print("ENJOY YOUR MEAL!", LINE2(0));
        __delay_ms(5000);
        clear_screen();

        screen_flag = MENU_SCREEN;

    }
        
        
}

void heat_food(void){
    sec = 30;
    min = 0;
    TMR2ON = 1;
    FAN = ON;
    screen_flag = DISPLAY_TIME;
}

