/*
 * input_processing.c
 *
 *  Created on: Oct 15, 2025
 *      Author: ACER
 */
#include "main.h"
#include "input_reading.h"

enum ButtonState { BUTTON_RELEASED, BUTTON_PRESSED, BUTTON_PRESSED_MORE_THAN_1_SECOND };
enum ButtonState buttonState = BUTTON_RELEASED;
enum ButtonState buttonpreState = BUTTON_RELEASED;

static int num = 0;

void Mode(int num) {
	switch (num) {
	case 0:
		HAL_GPIO_WritePin(GPIOA, b1_led_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, b2_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b3_led_Pin, SET);
		break;
	case 1:
		HAL_GPIO_WritePin(GPIOA, b1_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b2_led_Pin, RESET);
		HAL_GPIO_WritePin(GPIOA, b3_led_Pin, SET);
		break;
	case 2:
		HAL_GPIO_WritePin(GPIOA, b1_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b2_led_Pin, SET);
		HAL_GPIO_WritePin(GPIOA, b3_led_Pin, RESET);
		break;
	}
}

void fsm_for_input_processing(void) {
	Mode(num);
    switch (buttonState) {
        case BUTTON_RELEASED:
            if (is_button_pressed(0)) {
                buttonState = BUTTON_PRESSED;
                // INCREASE VALUE OF PORT A BY ONE UNIT
            }
            buttonpreState = BUTTON_RELEASED;
            break;
        case BUTTON_PRESSED:
        	if (buttonState == BUTTON_PRESSED && buttonpreState == BUTTON_RELEASED) {
        		if(num < 2) {
        			num++;
        		} else {
        			num = 0;
        		}
        	}
            if (!is_button_pressed(0)) {
                buttonState = BUTTON_RELEASED;
            } else {
                if (is_button_pressed_1s(0)) {
                    buttonState = BUTTON_PRESSED_MORE_THAN_1_SECOND;
                }
            }
            buttonpreState = BUTTON_PRESSED;
            break;
        case BUTTON_PRESSED_MORE_THAN_1_SECOND:
            if (!is_button_pressed(0)) {
                buttonState = BUTTON_RELEASED;
            }
            // todo
            break;
    }
}

