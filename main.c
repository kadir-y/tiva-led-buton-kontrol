#include "stdint.h"
#include "stdbool.h"
#include "inc/tm4c123gh6pm.h"
#include "driverlib/sysctl.h"


void delay_ms(uint32_t ms) { SysCtlDelay((SysCtlClockGet() / 3000) * ms); }

void GpioInitSettings() {
    SYSCTL_RCGCGPIO_R = SYSCTL_RCGCGPIO_R | 0x20;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x01;
    GPIO_PORTF_DIR_R |= 0x0E;
    GPIO_PORTF_AFSEL_R = 0x00;
    GPIO_PORTF_DEN_R = 0x1F;
    GPIO_PORTF_PUR_R |= 0x11;
}


int main(void) {
    GpioInitSettings();

    uint32_t period_ms = 500;
    uint32_t sw2_pressed = 0;
    uint32_t sw1_pressed = 0;
    uint32_t a = 0;
    uint32_t repeat_count = period_ms / 20;

    while(1){
      if ((GPIO_PORTF_DATA_R & 0x01) == 0 && sw2_pressed == 0){
          sw2_pressed = 1;
          if (period_ms > 100) {
              period_ms -= 100;
              repeat_count = period_ms / 20;
          }
      }

      if ((GPIO_PORTF_DATA_R & 0x01) == 0x01 && sw2_pressed == 1) {
          sw2_pressed = 0;
      }

      if ((GPIO_PORTF_DATA_R & 0x10) == 0 && sw1_pressed == 0){
          sw1_pressed = 1;
          if (period_ms < 500) {
              period_ms += 100;
              repeat_count = period_ms / 20;
          }
      }

      if ((GPIO_PORTF_DATA_R & 0x10) == 0x10 && sw1_pressed == 1) {
          sw1_pressed = 0;
      }

      if (a == 0) {

          // this part simply toggles the LED
          if ((GPIO_PORTF_DATA_R & 0b0010) == 0b0010) {
              GPIO_PORTF_DATA_R &= 0b11111101;
          } else {
              GPIO_PORTF_DATA_R |= 0b0010;
          }
          a = repeat_count;

      }

      a--;
      delay_ms(20);
    }
}
