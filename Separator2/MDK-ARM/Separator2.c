#include "main.h"
#include <stdbool.h>

#define BAT_24V
#define DEBOUNCE_CONNECT 60 //On period 60:3sec at 50mS interval 
#define DEBOUCE_LOW_VOLT 100 //Low Voltage period, 100:5sec at 50ms interval
#define MARGIN_CONNECT_V 0.5f
#define MAINSW_OFF_V 5.0f

//Voltage Settings
#ifdef BAT_24V
//#define CONN_TH 27.2  //New Japan Yacht value
#define CONN_TH 18.0f  //Allowed connection voltage
#define DISCON_TH 16.0f  //Voltage drop detection when the cell is running.
#define LOWBAT_TH 21.0f  //Low voltage protection: If the voltage remains below this level for an extended period while connected, the connection will be terminated.
#else

//#define DISCON_TH 11.8  //New Japan Yacht value
#define CONN_TH 9.0
#define DISCON_TH 8.0
#define LOWBAT_TH 10.5f
#endif

#define ST_DISCONNECTED 0    //Idle or Off
#define ST_WAIT_CONNECT 1    //debouceing
#define ST_CONNECTED 2       //Connected
#define ST_WAIT_LOW_DISCONNECT 3  //at low bat

uint16_t mainbat_val;
uint16_t subbat_val;
float mainbat;
float subbat;
uint8_t SMQ;
uint32_t          g_timer    = 0;

void mainbatConnect(void){
	GPIOA->BSRR |= GPIO_BSRR_BS_6;
}

void mainbatDiconnect(void){
	GPIOA->BRR |= GPIO_BSRR_BS_6;
}

void readAdcs(void){
	mainbat_val = readAdc(3);
	subbat_val = readAdc(2);
	mainbat = ((float)mainbat_val)/(float)112;
	subbat = ((float)subbat_val)/(float)112;
}

void initSeparator2(void){
//	initEngineSensor();
	mainbatDiconnect();
	SMQ=ST_DISCONNECTED;
	g_timer    = 0;
}


uint8_t BATQ=0;
uint8_t conFlg=0;
void separator2_main(void){
	
	//Separator Function
	readAdcs();	//read battery voltage
	
	//if main SW off, relay off
	if(subbat<MAINSW_OFF_V){
		mainbatDiconnect();
		SMQ=ST_DISCONNECTED;
	}
		
	switch(SMQ){
//		case ST_DISCONNECTED:
		case 0:
			if((mainbat >= CONN_TH) &&
				(mainbat > subbat + MARGIN_CONNECT_V)){
					g_timer=0;
					SMQ=ST_WAIT_CONNECT;
				}
				break;
//		case ST_WAIT_CONNECT:
		case 1:
			if((mainbat < CONN_TH) ||
				(mainbat <= subbat + MARGIN_CONNECT_V)){
					SMQ=ST_DISCONNECTED;
			}else{
				if(!(subbat<MAINSW_OFF_V)){
					g_timer++;
					if(g_timer >= DEBOUNCE_CONNECT){
						mainbatConnect();
						SMQ=ST_CONNECTED;
					}
				}
			}
			break;
//		case ST_CONNECTED:
		case 2:
			//cell?
			if(mainbat < DISCON_TH){
				mainbatDiconnect();
				SMQ=ST_DISCONNECTED;
				break;
			}
			//low bat?
			if(mainbat<=LOWBAT_TH){
				g_timer=0;
				SMQ=ST_WAIT_LOW_DISCONNECT;
			}
			//main sw off -> all off
			if(subbat<MAINSW_OFF_V){
				mainbatDiconnect();
				SMQ=ST_DISCONNECTED;
			}
			break;
//		case ST_WAIT_LOW_DISCONNECT:
		case 3:
			if(subbat<MAINSW_OFF_V){		//+++260519
				mainbatDiconnect();
				SMQ=ST_DISCONNECTED;
			}else{
				//cell?
				if(mainbat<DISCON_TH){
					mainbatDiconnect();
					SMQ=ST_DISCONNECTED;
					break;
				}
				//mainbat recovered?
				if(mainbat>LOWBAT_TH){
					SMQ=ST_CONNECTED;
					break;
				}
				//low bat continue countup
				g_timer++;
				if(g_timer >= DEBOUCE_LOW_VOLT){
					mainbatDiconnect();
					SMQ=ST_DISCONNECTED;
				}
			}
			break;
		default:
			SMQ=ST_DISCONNECTED;
			g_timer=0;
			break;
	}
	
	//Start Sensor Function
//	checkEngineStatus();

	wait10ms();wait10ms();wait10ms();wait10ms();wait10ms();
}

