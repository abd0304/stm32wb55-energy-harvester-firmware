/**
 * @file motor_control.h
 * @brief Motor control functions for initialization, speed, direction, step mode,
 *        and auxiliary power/switch management.
 *
 * This module provides high-level APIs to operate the stepper motor driver (STSPIN220),
 * including:
 * - Initialization of GPIO and PWM
 * - Motor speed and direction control
 * - Step mode configuration (full, half, quarter, eighth step)
 * - Step counting with interrupt-based PWM stop
 * - Enabling/disabling Buck-Boost converter and external switch
 *
 * Created on: May 5, 2025
 * Author: THEBE
 */

#ifndef INC_MOTOR_CONTROL_H_
#define INC_MOTOR_CONTROL_H_


#include "main.h"

// Richtungskonstanten
#define MOTOR_FORWARD  1
#define MOTOR_BACKWARD 0
/*********************************/

typedef enum {
    MOTOR_MODE_FULL_STEP = 0,   // MODE1=0, MODE2=0
    MOTOR_MODE_HALF_STEP,       // MODE1=1, MODE2=0
    MOTOR_MODE_QUARTER_STEP,    // MODE1=0, MODE2=1
    MOTOR_MODE_EIGHTH_STEP      // MODE1=1, MODE2=1
} MotorMode_t;

extern TIM_HandleTypeDef htim1;
extern volatile uint32_t step_count;
extern volatile uint32_t target_steps;

// Funktionen zur Motorsteuerung
/**
 * @brief Initializes the motor driver and sets the default state.
 *
 * - Configures the motor mode (step resolution).
 * - Sets DIR, STBY, and EN pins to default logic levels.
 *
 * @param mode Step mode to initialize (e.g., full, half, quarter, eighth step).
 */
void Motor_Init(MotorMode_t mode);

/**
 * @brief Sets the motor speed by adjusting the PWM duty cycle.
 *
 * The input speed value must not exceed the timer's auto-reload register (ARR).
 *
 * @param speed Desired PWM duty cycle.
 */
void SetMotorSpeed(uint16_t speed);

/**
 * @brief Sets the motor rotation direction.
 *
 * @param direction Use MOTOR_FORWARD or MOTOR_BACKWARD.
 */
void SetMotorDirection(uint8_t direction);

/**
 * @brief Starts the motor by enabling EN and STBY pins.
 */
void Motor_Start(void);

/**
 * @brief Stops the motor by disabling EN while keeping STBY active.
 */
void Motor_Stop(void);

/**
 * @brief Moves the motor a defined number of steps at a given speed and direction.
 *
 * This function:
 * - Resets the step counter.
 * - Configures the direction and speed.
 * - Starts the PWM with interrupt enabled for step counting.
 *
 * @param steps Number of steps to execute.
 * @param direction Rotation direction (MOTOR_FORWARD or MOTOR_BACKWARD).
 * @param speed PWM duty cycle for step speed.
 */
void Motor_MoveSteps(uint32_t steps, uint8_t direction, uint16_t speed);

/**
 * @brief Configures the motor step mode resolution.
 *
 * - FULL_STEP, HALF_STEP, QUARTER_STEP, or EIGHTH_STEP.
 * - Controls MODE1 and MODE2 pins accordingly.
 *
 * @param mode Step mode to configure.
 */
void SetMotorMode(MotorMode_t mode);

/**
 * @brief Timer PWM callback to count executed steps.
 *
 * Increments step counter on each pulse.
 * Stops PWM and disables the driver when the target step count is reached.
 *
 * @param htim Pointer to the timer handle structure.
 */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim);
/**
 * @brief Enables the Buck-Boost converter by setting its control pin high.
 */
void Enable_Buck_Boost(void);

/**
 * @brief Disables the Buck-Boost converter by setting its control pin low.
 */
void Disable_Buck_Boost(void);

/**
 * @brief Enables the external switch by setting its control pin high.
 */
void Enable_Switch(void);

/**
 * @brief Disables the external switch by setting its control pin low.
 */
void Disable_Switch(void);

/********************************/

#endif /* INC_MOTOR_CONTROL_H_ */
