 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
� [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include "mcc_generated_files/system/system.h"
#include <util/delay.h>

//Definitions 
// Value to load into the TCB0 CCMP register for the 1s timer interrupt; CCMP = (F_CPU / Prescaler) * Desired_Time
#define TIMER_PERIOD_1S     (19530U) 
// Value to load into the TCB0 CCMP register for the 200 ms timer interrupt; CCMP = (F_CPU / Prescaler) * Desired_Time
#define TIMER_PERIOD_200MS  (3906U) 
// value to clear TCB0 Counter
#define TIMER_COUNTER_CLEAR  (0x00)

// Global Variables 
static bool blinkIntervalState = false; 
static volatile bool isSwitchPressed = false; 

void DetectSwitchPress(void)
{
    // Debounce delay
    _delay_ms(20);
    if (!(SW0_GetValue()))
    {   
        isSwitchPressed = true;
    }
}

void ToggleLED(void)
{
    LED0_Toggle(); 
}

static void TCB0_Reset(void)
{
    TCB0_ClearCaptInterruptFlag();    
    TCB0_Write(TIMER_COUNTER_CLEAR);
    TCB0_DisableCaptInterrupt();
}

static void VaryLEDBlinkTime(void)
{    
    LED0_SetLow();
    // Toggles the state of the LED blinking speed
    blinkIntervalState = !blinkIntervalState; 
    // Disables the TCB0 interrupt to prevent ISR execution during the CCMP update and resets the timer counter
    TCB0_Reset(); 
    // Updates the timer compare value based on the current blink interval state
    if (blinkIntervalState == false)
    {
        TCB0_CaptureCompareWrite(TIMER_PERIOD_1S);
        printf("LED blinking interval changed to 2s\r\n");
    }
    else
    {
        TCB0_CaptureCompareWrite(TIMER_PERIOD_200MS);
        printf("LED blinking interval changed to 400 ms\r\n");
    }
    TCB0_EnableCaptInterrupt();
}

int main(void)
{
    SYSTEM_Initialize();
    
    // Sets the interrupt handler for the timer interrupt. LED0 toggles when the timer interrupt occurs. 
    TCB0_CaptureCallbackRegister(ToggleLED);
    
    // Sets the interrupt handler for the switch press
    SW0_SetInterruptHandler(DetectSwitchPress); 
    
    printf("***************PRINTING LED BLINK INTERVAL TIME***************\r\n");
    printf("LED blink interval is 2s \r\n");
    while (1) 
    {
        if (isSwitchPressed)
        {
            VaryLEDBlinkTime();
            isSwitchPressed = false;
        }
    }

    return 0;
}