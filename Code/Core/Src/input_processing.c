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
static int num = 0;
static int counter = 0;

//TRAFFIC LED
//Flag
static int yellowFlag = 0;
static int greenFlag = 1;
static int redFlag = 0;
//Time
static int yellowTime = 20;
static int greenTime = 30;
static int redTime = 50;
//Counter
static int yellowcounter = 20;
static int greencounter = 30;
static int redcounter = 50;


//7-SEGMENTS LED



void increasetime() {
}

void setTimeNum() {
}

void resetcounter() {
	yellowcounter = yellowTime;
	redcounter = redTime;
	greencounter  = greenTime;
}

void checkFlag() {
	if (greenFlag && greencounter <= 0) {
		greenFlag = 0;
		yellowFlag = 1;
		redFlag = 0;
		yellowcounter = yellowTime;
	}

	else if (yellowFlag && yellowcounter <= 0) {
		yellowFlag = 0;
		redFlag = 1;
		redcounter = redTime;
	}

	else if (redFlag && redcounter <= 0) {
		redFlag = 0;
		greenFlag = 1;
		greencounter = greenTime;
	}
}


void NormalRun() {
	checkFlag();

	if (greenFlag) {
		greencounter--;
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, SET);
	}
	else if (yellowFlag) {
		yellowcounter--;
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, RESET);
	}
	else if (redFlag) {
		redcounter--;
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, SET);
	}
}


void Mode(int num) {
	switch (num) {
	case 0: //Adjust red
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, RESET);
		break;
	case 1: //Adjust amber
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, RESET);
		break;
	case 2: //Adjust green
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_1_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, RESET);
		break;
	default: //Normal
		NormalRun();
		HAL_GPIO_WritePin(GPIOA, GREEN_LED_2_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, YELLOW_LED_2_Pin, SET);
		break;
	}
}

void fsm_for_input_processing(void) {
	Mode(num);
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
                if (num < 3) num++;
                else num = 0;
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
                    if (num < 3) num++;
                    else num = 0;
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
                increasetime(); // TODO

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
            // TODO: decrease timer every 1s
            break;
    }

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
            	setTimeNum();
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
            // TODO: set timer continuously while holding
            break;
    }
}

