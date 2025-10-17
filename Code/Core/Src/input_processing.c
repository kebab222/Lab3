/*
 * input_processing.c
 *
 *  Created on: Oct 15, 2025
 *      Author: ACER
 */
#include "main.h"
#include "input_reading.h"

//BUTTON
enum ButtonState { BUTTON_RELEASED, BUTTON_PRESSED, BUTTON_PRESSED_MORE_THAN_1_SECOND };
enum ButtonState buttonState[3] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};
enum ButtonState buttonpreState[3] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};

//MODE
static int num = 3;
static int counter = 0;

//TRAFFIC LED
//Flag
static int yellowFlag1 = 0;
static int greenFlag1 = 1;
static int redFlag1 = 0;
static int yellowFlag2 = 0;
static int greenFlag2 = 0;
static int redFlag2 = 1;
//Time
static int yellowTime = 200;
static int greenTime = 1000;
static int redTime = 1200;
static int yellowTimetemp = 200;
static int greenTimetemp = 1000;
static int redTimetemp = 1200;
//Counter
static int yellowcounter1 = 200;
static int greencounter1 = 1000;
static int redcounter1 = 1200;
static int yellowcounter2 = 200;
static int greencounter2 = 1000;
static int redcounter2 = 1200;

//7-SEGMENTS LED
void resetclk1() {
	HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(E1_GPIO_Port, E1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_SET);
}

void resetclk2() {
	HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EE1_GPIO_Port, EE1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_SET);
}

void resetclk3() {
	HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(E2_GPIO_Port, E2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_SET);
}

void resetclk4() {
	HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(EE2_GPIO_Port, EE2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_SET);
}

void display7SEG1(int num) {
	switch (num) {
		case 0:
			resetclk1();
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E1_GPIO_Port, E1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			break;

		case 1:
			resetclk1();
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			break;

		case 2:
			resetclk1();
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E1_GPIO_Port, E1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			break;

		case 3:
			resetclk1();
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			break;

		case 4:
			resetclk1();
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			break;

		case 5:
			resetclk1();
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			break;

		case 6:
			resetclk1();
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E1_GPIO_Port, E1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			break;

		case 7:
			resetclk1();
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			break;

		case 8:
			resetclk1();
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E1_GPIO_Port, E1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			break;

		case 9:
			resetclk1();
			HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F1_GPIO_Port, F1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C1_GPIO_Port, C1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
			break;
	}
}
void display7SEG2(int num) {
	switch (num) {
		case 0:
			resetclk2();
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE1_GPIO_Port, EE1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			break;
		case 1:
			resetclk2();
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			break;
		case 2:
			resetclk2();
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE1_GPIO_Port, EE1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			break;
		case 3:
			resetclk2();
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			break;
		case 4:
			resetclk2();
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			break;
		case 5:
			resetclk2();
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			break;
		case 6:
			resetclk2();
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE1_GPIO_Port, EE1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			break;
		case 7:
			resetclk2();
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			break;
		case 8:
			resetclk2();
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE1_GPIO_Port, EE1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			break;
		case 9:
			resetclk2();
			HAL_GPIO_WritePin(GG1_GPIO_Port, GG1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB1_GPIO_Port, BB1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC1_GPIO_Port, CC1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF1_GPIO_Port, FF1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD1_GPIO_Port, DD1_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(AA1_GPIO_Port, AA1_Pin, GPIO_PIN_RESET);
			break;
	}
}

void display7SEG3(int num) {
	switch (num) {
		case 0:
			resetclk3();
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E2_GPIO_Port, E2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			break;
		case 1:
			resetclk3();
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			break;
		case 2:
			resetclk3();
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E2_GPIO_Port, E2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			break;
		case 3:
			resetclk3();
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			break;
		case 4:
			resetclk3();
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			break;
		case 5:
			resetclk3();
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			break;
		case 6:
			resetclk3();
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E2_GPIO_Port, E2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			break;
		case 7:
			resetclk3();
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			break;
		case 8:
			resetclk3();
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E2_GPIO_Port, E2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			break;
		case 9:
			resetclk3();
			HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C2_GPIO_Port, C2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F2_GPIO_Port, F2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
			break;
	}
}

void display7SEG4(int num) {
	switch (num) {
		case 0:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE2_GPIO_Port, EE2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_RESET);
			break;
		case 1:
			resetclk4();
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			break;
		case 2:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE2_GPIO_Port, EE2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			break;
		case 3:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			break;
		case 4:
			resetclk4();
			HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			break;
		case 5:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			break;
		case 6:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE2_GPIO_Port, EE2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			break;
		case 7:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			break;
		case 8:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(EE2_GPIO_Port, EE2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			break;
		case 9:
			resetclk4();
			HAL_GPIO_WritePin(AA2_GPIO_Port, AA2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(BB2_GPIO_Port, BB2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(CC2_GPIO_Port, CC2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(FF2_GPIO_Port, FF2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(GG2_GPIO_Port, GG2_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(DD2_GPIO_Port, DD2_Pin, GPIO_PIN_RESET);
			break;
	}
}


void increasetime() {
	if(num == 0) {
		greenTimetemp+=100;
		redTimetemp+=100;
	}
	else if (num == 1) {
		yellowTimetemp+=100;
		redTimetemp+=100;
	}
	else if (num == 2) {
		greenTimetemp+=100;
		redTimetemp+=100;
	}
}

void decreasetime() {
	if(num == 0) {
		greenTimetemp-=100;
		redTimetemp-=100;
	}
	else if (num == 1) {
		yellowTimetemp-=100;
		redTimetemp-=100;
	}
	else if (num == 2) {
		greenTimetemp-=100;
		redTimetemp-=100;
	}
}

void setTimenum() {
	greenTime = greenTimetemp;
	yellowTime = yellowTimetemp;
	redTime = redTimetemp;
}



void resetcounter() {
	yellowcounter1 = yellowTime;
	redcounter1 = redTime;
	greencounter1  = greenTime;
	yellowcounter2 = yellowTime;
	redcounter2 = redTime;
	greencounter2  = greenTime;
}

void checkFlag() {
	if (greenFlag1 && greencounter1 <= 0) {
		greenFlag1 = 0;
		yellowFlag1 = 1;
		yellowcounter1 = yellowTime;

		greenFlag2 = 0;
		yellowFlag2 = 0;
		redFlag2 = 1;
	}

	else if (yellowFlag1 && yellowcounter1 <= 0) {
		yellowFlag1 = 0;
		redFlag1 = 1;
		redcounter1 = redTime;

		redFlag2 = 0;
		greenFlag2 = 1;
		greencounter2 = greenTime;
	}

	else if (greenFlag2 && greencounter2 <= 0) {
		greenFlag2 = 0;
		yellowFlag2 = 1;
		yellowcounter2 = yellowTime;
	}

	else if (yellowFlag2 && yellowcounter2 <= 0) {
		yellowFlag2 = 0;
		redFlag2 = 1;
		redcounter2 = redTime;

		redFlag1 = 0;
		greenFlag1 = 1;
		greencounter1 = greenTime;
	}
}

void updateLEDs() {
	HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, greenFlag1 ? RESET : SET);
	HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, yellowFlag1 ? RESET : SET);

	HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, greenFlag2 ? RESET : SET);
	HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, yellowFlag2 ? RESET : SET);
}

void update7SEG() {
	int value1 = 0; int value2 = 0;
	if (greenFlag1) {
		value1 = greencounter1/100;
		value2 = redcounter2/100;
		display7SEG1(value1/10);
		display7SEG2(value1%10);
		display7SEG3(value2/10);
		display7SEG4(value2%10);
	}
	else if (yellowFlag1) {
		value1 = yellowcounter1/100;
		value2 = redcounter2/100;
		display7SEG1(value1/10);
		display7SEG2(value1%10);
		display7SEG3(value2/10);
		display7SEG4(value2%10);
	}
	else if (redFlag1) {
		value1 = redcounter1/100;
		display7SEG1(value1/10);
		display7SEG2(value1%10);
		if (greenFlag2) {
			value2 = greencounter2/100;
			display7SEG3(value2/10);
			display7SEG4(value2%10);
		}
		else if (yellowFlag2) {
			value2 = yellowcounter2/100;
			display7SEG3(value2/10);
			display7SEG4(value2%10);
		}
	}
}
static int seg7Delay = 100;
void NormalRun() {
	checkFlag();

	if (greenFlag1) {
		greencounter1--;
		redcounter2--;
	}
	else if (yellowFlag1) {
		yellowcounter1--;
		redcounter2--;
	}
	else if (redFlag1) {
		redcounter1--;
		if (greenFlag2) {
			greencounter2--;
		}
		else if (yellowFlag2) {
			yellowcounter2--;
		}
	}
	updateLEDs();
	if(seg7Delay >= 100) {
		seg7Delay = 0;
		update7SEG();
	} else {
		seg7Delay++;
	}
}
static int blinking = 0;

void Mode(int num) {
	int value = 0;
	switch (num) {
	case 0: //Adjust green
		value = greenTimetemp/100;
		if(blinking >= 10) {
			blinking = 0;
			display7SEG4(0);
		} else if(blinking == 0) {
			blinking++;
			resetclk3();
		} else blinking++;
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, RESET);
		display7SEG1(value/10);
		display7SEG2(value%10);
		break;
	case 1: //Adjust amber
		value = yellowTimetemp/100;
		if(blinking >= 10) {
			blinking = 0;

			display7SEG4(1);
		} else if(blinking == 0) {
			blinking++;
			resetclk3();
		} else blinking++;
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, SET);
		display7SEG1(value/10);
		display7SEG2(value%10);
		break;
	case 2: //Adjust red
		value = redTimetemp/100;
		if(blinking >= 10) {
			blinking = 0;
			display7SEG4(2);
		} else if(blinking == 0) {
			blinking++;
			resetclk3();
		} else blinking++;
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, SET);
		display7SEG1(value/10);
		display7SEG2(value%10);
		break;
	default: //Normal
		NormalRun();
		NormalRun();
		break;
	}
}

void fsm_for_input_processing(void) {
	Mode(num);

    // ================= BUTTON 2 =================
    switch (buttonState[2]) {
        case BUTTON_RELEASED:
            if (is_button_pressed(2)) {
                buttonState[2] = BUTTON_PRESSED;
            }
            buttonpreState[2] = BUTTON_RELEASED;
            break;

        case BUTTON_PRESSED:
            if (buttonState[2] == BUTTON_PRESSED && buttonpreState[2] == BUTTON_RELEASED) {
                // TODO: set timer
            	setTimenum();
            	resetcounter();
            }

            if (!is_button_pressed(2)) {
                buttonState[2] = BUTTON_RELEASED;
            } else if (is_button_pressed_1s(2)) {
                buttonState[2] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
            }

            buttonpreState[2] = BUTTON_PRESSED;
            break;

        case BUTTON_PRESSED_MORE_THAN_1_SECOND:
            if (!is_button_pressed(2)) {
                buttonState[2] = BUTTON_RELEASED;
                counter = 0;
            }
            break;
    }

    // ================= BUTTON 0 =================
    switch (buttonState[0]) {
        case BUTTON_RELEASED:
            if (is_button_pressed(0)) {
                buttonState[0] = BUTTON_PRESSED;
            }
            buttonpreState[0] = BUTTON_RELEASED;
            break;

        case BUTTON_PRESSED:
            if (buttonState[0] == BUTTON_PRESSED && buttonpreState[0] == BUTTON_RELEASED) {
            	if(num == 3) resetcounter();
                if (num < 3) num++;
                else {
                	num = 0;
					greenTimetemp = greenTime;
					yellowTimetemp = yellowTime;
					redTimetemp = redTime;

                }
            }

            if (!is_button_pressed(0)) {
                buttonState[0] = BUTTON_RELEASED;
            } else if (is_button_pressed_1s(0)) {
                buttonState[0] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
            }

            buttonpreState[0] = BUTTON_PRESSED;
            break;

        case BUTTON_PRESSED_MORE_THAN_1_SECOND:
            if (!is_button_pressed(0)) {
                buttonState[0] = BUTTON_RELEASED;
                counter = 0;
            } else {
                if (counter < 50) counter++;
                else {
                    counter = 0;
                    if (num == 3) resetcounter();
                    if (num < 3) num++;
                    else {
        				greenTimetemp = greenTime;
        				yellowTimetemp = yellowTime;
        				redTimetemp = redTime;
                    	num = 0;
                    }
                }
            }
            break;
    }

    // ================= BUTTON 1 =================
    switch (buttonState[1]) {
        case BUTTON_RELEASED:
            if (is_button_pressed(1)) {
                buttonState[1] = BUTTON_PRESSED;
            }
            buttonpreState[1] = BUTTON_RELEASED;
            break;

        case BUTTON_PRESSED:
            if (buttonState[1] == BUTTON_PRESSED && buttonpreState[1] == BUTTON_RELEASED) {
                if (num<3) increasetime();
            }

            if (!is_button_pressed(1)) {
                buttonState[1] = BUTTON_RELEASED;
            } else if (is_button_pressed_1s(1)) {
                buttonState[1] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
            }

            buttonpreState[1] = BUTTON_PRESSED;
            break;

        case BUTTON_PRESSED_MORE_THAN_1_SECOND:
            if (!is_button_pressed(1)) {
                buttonState[1] = BUTTON_RELEASED;
                counter = 0;
            }
            else {
				if (counter < 50) counter++;
				else {
					counter = 0;
					decreasetime();
				}
			}
            break;
    }

}

