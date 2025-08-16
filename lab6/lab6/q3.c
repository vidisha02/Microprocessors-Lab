#include <at89c5131.h>

int count = 0;
int high = 0xEF;
int low = 0xBA;
sbit LED1= P0^7;


void timer0_isr () interrupt 1
{
   LED1 = ~LED1;
   //Reload values for TH0 and TL0. Start timer 0.
	TH0 = high; 
	TL0 = low;
}

void timer1_isr () interrupt 3
{
   //LED2 = ~LED2;
   //Reload values for TH1 and TL1. Start timer 1.
	count = count+1;
   TH1 =  0xD8;
	TL1 =  0xF0;
}

//Main function
void main(void)
{	

	TMOD = 0x11; //mode 1 timer 0 and timer 1
	TH0 = high;  //Values for Timer 0 TH0
	TH1 =  0xD8; //Values for Timer 1 TH1
	TL0 = low; //Values for Timer 0 TL0
	TL1 =  0xF0; //Values for Timer 1 TL1
	ET0 = 1; //activate interrupts for both timers
	ET1 = 1;
	EA = 1;  //activate global interrupts
	TR0 = 1; //start timer 0
	TR1 = 1; //start timer 1
	
	while(1){
		if(count == 1){
			high = 0xEF;
			low = 0xBA;
		}
		else if(count==100){
			high = 0xF1;  //Values for Timer 0 TH0
			low = 0x89; //Values for Timer 0 TL0
		}
		else if(count==250){
			high = 0xF2; 
			low = 0xFB; 
		}
		else if(count==450){
			high = 0xF3; 
			low = 0xCB; 
		}
		else if(count==550){
			high = 0xF5; 
			low = 0x26; 
		}
		else if(count==750){
			high = 0xF6; 
			low = 0x3C; 
		}
		else if(count==900){
			high = 0xF7; 
			low = 0x52; 
		}
		else if(count==1100){
			high = 0xF7; 
			low = 0xDD; 
		}
		else if(count==1200){
		count = 0;
		}
	}
}