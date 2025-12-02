/*
 * File:   main.c
 * Author: Prabhath Buddhika
 *
 * Created on November 9, 2025, 10:40 AM
 */

/* A 4MHx crystal oscillator is assumed.
 * therefore, internal clock source frequency will be 4MHz/4 = 1MHz.
 * This will be pre-scaled by a ratio of 1:32 such that the clock frequency 
 * that comes to the timer0 becomes 1MHz/32 = 31.25kHz.
 * This makes the period of this clock signal = 32us.
 * If we pre-set the TMR0 register to 6, then it will reach the overflow point 256
 * after exactly 250 clock cycles. 
 * That is equal to 250*32us = 8ms time period to overflow.
 * (Caution! pre-setting to 6 must be done every time TMR0 overflows.)
 * This implies that the timer0 overflow interrupt happening 125 times is equivalent 
 * to 1 second time period. (8ms*125 = 1000ms = 1s) 
 */

// CONFIG
#pragma config FOSC = XT        // Oscillator Selection bits (XT oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config BOREN = ON       // Brown-out Reset Enable bit (BOR enabled)
#pragma config LVP = ON         // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3/PGM pin has PGM function; low-voltage programming enabled)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

#include <xc.h>

//declare an integer variable to store the number of interrupts that occur.
//this goes upto 125 since we need 1s time periods. After that it will be
//pulled down to 0. Therefore, an 8 bit integer positive is good enough.
//Hence, unsigned char is used.
//This variable is made global to ensure that interrupt service routine can
//access it.
unsigned char counter = 0;

void main(void) {
    //LEDs are attached to PORTC.
    //Hence, PORTC is output and initial values of the bits are zeros.
    //Hence LEDs are OFF at the reset.
    TRISC = 0X00; //output direction
    PORTC = 0X00; //initially LEDs are OFF

    //Pre-set TMR0 register to 6 ensure 250 clocks per overflow
    TMR0 = 6;

    //Timer0 configurations are done here.
    OPTION_REG |= 0b00000100; //PS2:PS1:PS0 = 100 for 1:32 ratio. page 23 of the data sheet.
    OPTION_REG &= ~0b00000010;
    OPTION_REG &= ~0b00000001;
    OPTION_REG &= ~0b00100000; //select the internal clock source for the TIMER0
    OPTION_REG &= ~0b00001000; //assign the pre-scalar to Timer0

    //Timer0 Overflow Interrupt is configured here.
    INTCON |= 0b00100000; //fifth bit is the local enable, TMR0IE.
    INTCON |= 0b10000000; //seventh bit is the global interrupt enable, GIE.

    //since there's nothing to do after initial configurations, we will have 
    //an empty loop until interrupt triggers.
    while (1) {
    }
    return;
}

void __interrupt() isr() {
    INTCON &= ~0b00000100; //clear TMR0IF bit 
    TMR0 = 6; //be sure to pre-set the TMR0
    counter++; //increment counter variable until it records 125 interrupts
    if (counter == 125) { //on the 125th interrupt
        counter = 0; //make counter 0
        PORTC = ~PORTC; //complement PORTC pins to flip LEDS
    }
}

