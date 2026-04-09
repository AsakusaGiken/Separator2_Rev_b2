#include "main.h"

#define BUFSIZE 40

#define DISPLACEMENT 50  //unit:adc value
#define STABLEVALUE 4    //unit:adc value
#define STABLECOUNT 50     //unit:times(as second when the interval is 1sec)
#define CELLVOLTDISP 50

uint8_t MQ;
uint16_t voltageValueBuf[BUFSIZE];
uint32_t mvPos2=0;
uint16_t basisVoltage;
uint16_t preVoltage;
uint16_t lineVoltage;
uint32_t stableCnt;

void engineStatusOn(void){
	GPIOB->BSRR |= GPIO_BSRR_BS_1;
}

void engineStatusOff(void){
	GPIOB->BRR |= GPIO_BSRR_BS_1;
}



void firstBasisVoltageSet(void){
	int i;
	for(i=0; i<BUFSIZE; i++){
		voltageValueBuf[i] = readAdc(0);
		wait10ms();wait10ms();wait10ms();
	}
}




void setBasisVoltage(uint16_t nowVoltage){
	uint32_t temp,i;
	voltageValueBuf[mvPos2] = nowVoltage;
	mvPos2++;
	if(mvPos2 >= BUFSIZE) mvPos2=0;
	temp=0;
	for(i=0; i<BUFSIZE; i++){
		temp += voltageValueBuf[i];
	}
	basisVoltage = (uint16_t)(temp / (uint32_t)(BUFSIZE));
	preVoltage = basisVoltage;
}


void initEngineSensor(void){
	MQ=0;
	firstBasisVoltageSet();
	engineStatusOff();
}


int32_t vdist;
/*
float vdist2;
float pre_mainbat_vol;
extern float mainbat_vol;
uint16_t vdist;
*/
void checkEngineStatus(void){
/*	
	lineVoltage = readAdc(0);
	setBasisVoltage(lineVoltage);  //mv culc
	
	if(basisVoltage>1400){
		engineStatusOn();
	}else{
		engineStatusOff();
	}
*/	
/*	
	if(lineVoltage > (basisVoltage+(uint16_t)(DISPLACEMENT))){
		engineStatusOn();
	}else if(lineVoltage < (basisVoltage-(uint16_t)(DISPLACEMENT))){
		engineStatusOff();
	}
*/

	
	/*
	lineVoltage = readAdc(0);
	vdist = (int32_t)preVoltage - (int32_t)lineVoltage;
	if((vdist > 20) || (vdist < -20)){
		MQ=1;
		engineStatusOn();
	}else{
		MQ=0;
		engineStatusOff();
	}
	
	preVoltage = lineVoltage;
	*/
	
/*	
	
	vdist2 = (pre_mainbat_vol - mainbat_vol)*1000;	
//	vdist = (uint16_t)(vdist2*1000);
//	if((vdist>300) || (vdist < -300)) vdist=0;  //noise cansel
	switch(MQ){
		case 0:
		  if((vdist2 > 100) || (vdist2 < -100)){
				MQ=1;
				//engineStatusOn();
				//stableCnt=0;
			}
			break;
		case 1:
			if((vdist2 > 100) || (vdist2 < -100)){
				MQ=2;
				engineStatusOn();
				stableCnt=0;
			}else{
				MQ=0;
			}
			break;
		case 2:
			if((vdist2 < 100) && (vdist2 > -100)){
				stableCnt++;
			}else{
				stableCnt=0;
			}
			if(stableCnt>(uint32_t)(STABLECOUNT)){
				engineStatusOff();
				//firstBasisVoltageSet();
				MQ = 0;
			}
			break;
	}
	pre_mainbat_vol = mainbat_vol;
*/	
	
	
	lineVoltage = readAdc(0);
	vdist = (int32_t)preVoltage - (int32_t)lineVoltage;
	if((vdist>300) || (vdist < -300)) vdist=0;  //noise cansel
	switch(MQ){
		case 0:
		  if((vdist > 100) || (vdist < -100)){
				MQ=1;
				//engineStatusOn();
				//stableCnt=0;
			}
			break;
		case 1:
			if((vdist > 100) || (vdist < -100)){
				MQ=2;
				engineStatusOn();
				stableCnt=0;
			}else{
				MQ=0;
			}
			break;
		case 2:
			if((vdist < 20) && (vdist > -20)){
				stableCnt++;
			}else{
				stableCnt=0;
			}
			if(stableCnt>(uint32_t)(STABLECOUNT)){
				engineStatusOff();
				//firstBasisVoltageSet();
				MQ = 0;
			}
			break;
		
	}
	preVoltage = lineVoltage;
	
	
	
/*	
			//Master Que
			switch(MQ){
				case 0:
				  setBasisVoltage(lineVoltage);  //mv culc
					if(lineVoltage > (basisVoltage+(uint16_t)(DISPLACEMENT))){
						MQ=1;
						//engineStatusOn();
						//stableCnt=0;
					}
				  break;
				case 1:
					setBasisVoltage(lineVoltage);  //mv culc
					if(lineVoltage > (basisVoltage+(uint16_t)(DISPLACEMENT))){
						MQ=2;
						engineStatusOn();
						stableCnt=0;
					}else{
						MQ=0;
					}
					break;
				case 2:	
          if(((preVoltage+(int16_t)(STABLEVALUE)) > lineVoltage) 	&&
						    ((preVoltage-(int16_t)(STABLEVALUE)) < lineVoltage)){
				    stableCnt++;
					}else{
						stableCnt=0;
					}
					if(stableCnt>(uint32_t)(STABLECOUNT)){
						engineStatusOff();
						firstBasisVoltageSet();
						MQ = 0;
					}						
				  break;
			}
			preVoltage = lineVoltage;
*/


}

void initTimers(void){
	//fck=16MHz=0.0625uS
	TIM2->PSC = 15999;  //fck/30=1count=0.0625uSx16000=1000uS/Count 1S=1000Count 
	TIM2->ARR = 1000;  //1S interval
	//TIM2->ARR = 100;  //1S interval
	TIM2->CNT = 0;
	TIM2->DIER |= TIM_DIER_UIE;  //interrupt enable
	TIM2->CR1 |= TIM_CR1_ARPE | TIM_CR1_URS | TIM_CR1_CEN;  //auto-reload en, overflow update, timer enable	
  
}


uint8_t ledStat;
void T2_Callback(void){
	checkEngineStatus();
	if(ledStat==0){
		ledOn();
		ledStat=1;
	}else{
		ledOff();
		ledStat=0;
	}
}



