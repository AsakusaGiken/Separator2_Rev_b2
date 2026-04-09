#include "main.h"

void ledOn(void){
	GPIOC->BSRR |= GPIO_BSRR_BS_15;
}

void ledOff(void){
	GPIOC->BRR |= GPIO_BSRR_BS_15;
}

void blink(uint32_t cnt){
	int i;
	for(i=0; i<cnt; i++){
		ledOn();
		wait100ms();
		ledOff();
		wait100ms();
	}
}



