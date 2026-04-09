/*
code for wait 

at 16MHz

*/
#include "main.h"




void wait10us(void){
	int32_t dummy=0;
//	int32_t cnt = 42;
		int32_t cnt = 21;
	while(cnt>0){
		dummy++;
		cnt--;
	}
}

void wait100us(void){
	int32_t dummy=0;
//	int32_t cnt = 525;
	int32_t cnt = 262;
	while(cnt>0){
		dummy++;
		cnt--;
	}
}

void wait1ms(void){
//	int32_t cnt = 4635;
	int32_t cnt = 2300;
	while(cnt>0){
		cnt--;
	}	
}

void wait_ms(uint32_t count){
	uint32_t j;
	for(j=0; j<count; j++){
		wait1ms();
	}
}

void wait10ms(void){
	wait1ms();wait1ms();wait1ms();wait1ms();wait1ms();
	wait1ms();wait1ms();wait1ms();wait1ms();wait1ms();
}

void wait100ms(void){
	wait10ms();wait10ms();wait10ms();wait10ms();wait10ms();
	wait10ms();wait10ms();wait10ms();wait10ms();wait10ms();
}

void wait1s(void){
	resetWDT();
	wait100ms();wait100ms();wait100ms();wait100ms();wait100ms();
	wait100ms();wait100ms();wait100ms();wait100ms();wait100ms();
}
