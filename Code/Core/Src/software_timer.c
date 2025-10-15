/*
 * software_timer.c
 *
 *  Created on: Oct 10, 2025
 *      Author: ACER
 */
#include "software_timer.h"

int TimerFlag = 0;
int Timer_counter = 0;
int TIMER_CYCLE = 10;

void setTimer(int duration) {
	Timer_counter = duration/TIMER_CYCLE;
	TimerFlag = 0;
}



void TimerRun() {
	if (Timer_counter > 0) {
		Timer_counter--;
	} else {
		TimerFlag = 1;
	}
}

