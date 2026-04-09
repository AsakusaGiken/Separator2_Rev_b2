#include "main.h"


//base clock 32MHz - around 8sec interval
void initIwdg(void){
	LL_RCC_LSI_Enable();
	while (LL_RCC_LSI_IsReady() != 1){}
	
	IWDG->KR = 0x0000CCCC;  //enable iwdt
	IWDG->KR = 0x00005555;  //enable setting
	IWDG->PR = 5;  //0:1/4 1:1/8 2:1/16 3:1/32 4:1/64 5:1/128 6:1/256 7:1/256 
	IWDG->RLR = 0x00000FFF & (0x00000D8D);  //down counter aound 10sec/at1/128
//  IWDG->RLR = 0x00000FFF & (0x000006A4);  //down counter aound 5sec/at1/128
	while(IWDG->SR){}	  //wait register update
	IWDG->KR = 0x0000AAAA;  //reset
}


void resetWDT(void){
	IWDG->KR = 0x0000AAAA;
}

