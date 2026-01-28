/*
 * File:   main.c
 */

#include <xc.h>
#include "clcd.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

static void init_config(void) {
    init_clcd();
}

void main(void) {
    init_config();

    while (1) {
        // 4 + '0' -> '4'
        clcd_print("HAPPY", LINE1(0));
        clcd_print("NEW", LINE2(5));
        clcd_print("YEAR", LINE3(8));
        clcd_print("2026", LINE4(12));
    }
    return;
}
