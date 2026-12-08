/*
 * motor_control.c
 *
 *  Created on: May 5, 2025
 *      Author: THEBE
 */
#include "motor_control.h"





void Motor_Init(MotorMode_t mode) {

    SetMotorMode( mode);
    HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STBY_GPIO_Port, STBY_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
}



void SetMotorSpeed(uint16_t speed) {
	  if (speed <= __HAL_TIM_GET_AUTORELOAD(&htim1)) {
	        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, speed); // Duty Cycle anpassen
	    }
}


void SetMotorDirection(uint8_t direction) {
    if (direction == MOTOR_FORWARD) {
        HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_SET);  // Vorwärts
    } else {
        HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_RESET); // Rückwärts
    }
}

void Motor_Start(void) {
	HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(STBY_GPIO_Port, STBY_Pin, GPIO_PIN_SET);
}

void Motor_Stop(void) {
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(STBY_GPIO_Port, STBY_Pin, GPIO_PIN_SET);
}

void Motor_MoveSteps(uint32_t steps, uint8_t direction, uint16_t speed) {
	step_count = 0;
	target_steps = steps;

	SetMotorDirection(direction);
	SetMotorSpeed(speed);

	HAL_TIM_PWM_Start_IT(&htim1, TIM_CHANNEL_1);
}
void SetMotorMode(MotorMode_t mode)
{
    switch (mode)
    {
        case MOTOR_MODE_FULL_STEP:
            HAL_GPIO_WritePin(MODE1_GPIO_Port, MODE1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MODE2_GPIO_Port, MODE2_Pin, GPIO_PIN_RESET);
            break;
        case MOTOR_MODE_HALF_STEP:
            HAL_GPIO_WritePin(MODE1_GPIO_Port, MODE1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(MODE2_GPIO_Port, MODE2_Pin, GPIO_PIN_RESET);
            break;
        case MOTOR_MODE_QUARTER_STEP:
            HAL_GPIO_WritePin(MODE1_GPIO_Port, MODE1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MODE2_GPIO_Port, MODE2_Pin, GPIO_PIN_SET);
            break;
        case MOTOR_MODE_EIGHTH_STEP:
            HAL_GPIO_WritePin(MODE1_GPIO_Port, MODE1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(MODE2_GPIO_Port, MODE2_Pin, GPIO_PIN_SET);
            break;
        default:

            break;
    }
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        step_count++;
        if (step_count == target_steps) {
        	 HAL_TIM_PWM_Stop_IT(htim, TIM_CHANNEL_1);
        	 HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
        	 HAL_GPIO_WritePin(STBY_GPIO_Port, STBY_Pin, GPIO_PIN_SET);
        }

    }
}
void Enable_Buck_Boost(void)
{
	 HAL_GPIO_WritePin(BUCK_BOOST_GPIO_Port, BUCK_BOOST_Pin, GPIO_PIN_SET);
}
void Disable_Buck_Boost(void)
{
	 HAL_GPIO_WritePin(BUCK_BOOST_GPIO_Port, BUCK_BOOST_Pin, GPIO_PIN_RESET);
}
void Enable_Switch(void)
{
	 HAL_GPIO_WritePin(SWITCH_GPIO_Port, SWITCH_Pin, GPIO_PIN_SET);
}
void Disable_Switch(void)
{
	 HAL_GPIO_WritePin(SWITCH_GPIO_Port, SWITCH_Pin, GPIO_PIN_RESET);
}
