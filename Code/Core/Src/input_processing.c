/*
 * input_processing.c
 *
 *  Created on: Oct 15, 2025
 *      Author: ACER
 */
#include "main.h"
#include "input_reading.h"

void reset() {
	HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_SET);
}
void display7SEG(int num) {
	switch (num) {
		case 1:
			resetclk();
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			break;
		case 2:
			resetclk();
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			break;
		case 3:
			resetclk();
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			break;
		case 4:
			resetclk();
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
			break;
		case 5:
			resetclk();
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			break;
		case 6:
			resetclk();
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
			break;
		case 7:
			resetclk();
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			break;
		case 8:
			resetclk();
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			break;
		case 9:
			resetclk();
			HAL_GPIO_WritePin(A_GPIO_Port, A_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			break;
		case 0:
			resetclk();
			HAL_GPIO_WritePin(B_GPIO_Port, B_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(F_GPIO_Port, F_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(D_GPIO_Port, D_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(G_GPIO_Port, G_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
			HAL_GPIO_WritePin(C_GPIO_Port, C_Pin, GPIO_PIN_RESET);
			break;
	}
}

enum ButtonState { BUTTON_RELEASED, BUTTON_PRESSED, BUTTON_PRESSED_MORE_THAN_1_SECOND };
enum ButtonState buttonState[3] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};
enum ButtonState buttonpreState[3] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};

static int num = 0;
static int counter = 0;

void increasetime() {
	if (is_button_pressed(1)) {
		HAL_GPIO_WritePin(GPIOA, b2_test_Pin, RESET);
	}
}

void setTimeNum() {
	if (is_button_pressed(2)) {
		HAL_GPIO_WritePin(GPIOA, b2_test_Pin, SET);
	}
	num = 0;
}

void normalRun(int counter) {
	if (counter >= 5) {
	  display7SEG (10 - counter) ;
	} else if (counter >= 0 && counter < 2) {
	  display7SEG (1 - counter) ;
	} else {
	  display7SEG (4 - counter) ;
	}
	if( counter >= 9) {
	  counter = 0;
	} else {
	  counter++;
	}
}

void Mode(int num) {
	switch (num) {
	case 0: //Adjust red
		HAL_GPIO_WritePin(GPIOA, b1_led_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, b2_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b3_led_Pin, SET);
		break;
	case 1: //Adjust amber
		HAL_GPIO_WritePin(GPIOA, b1_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b2_led_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, b3_led_Pin, SET);
		break;
	case 2: //Adjust green
		HAL_GPIO_WritePin(GPIOA, b1_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b2_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b3_led_Pin, RESET);
		break;
	default: //Normal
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
                if (num < 2) num++;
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
                    if (num < 2) num++;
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

