/*
 * motor_angle.h
 *
 *  Created on: May 5, 2025
 *      Author: THEBE
 */

#ifndef INC_MOTOR_ANGLE_H_
#define INC_MOTOR_ANGLE_H_


#include <stdint.h>


#define GRAD_PRO_STEP 		1.8f
#define REFERENCEFREQHZ 	36.4f
#define FREQRANGE 			4.2f

extern int32_t current_pos;
/**
 * @brief Calculates the alpha angle based on a measured frequency using an arccosine relationship.
 *
 * The function maps the frequency deviation from a reference frequency into an angle (in degrees)
 * using the following formula:
 *
 *     alpha = acos((reference_freq - measured_freq) / freq_range)
 *
 * The result is converted from radians to degrees.
 *
 * @param alpha           Pointer to a float to store the resulting angle in degrees.
 * @param measured_freq   The measured frequency in Hz.
 */
void CalculateAlpha(float *alpha, float measured_freq);
/**
 * @brief Moves the motor to a specified target angle in degrees.
 *
 * The function calculates the difference between the current motor angle and the target angle.
 * It then determines the direction and number of steps required to reach the target.
 * The motor is started, moved, and stopped once the target is reached.
 *
 * Constraints:
 * - If the target angle is above 90°, it is reset to 0° for safety or range limitation.
 *
 * @param zielwinkel_deg Target angle in degrees.
 */
void Motor_MoveToAngle(float zielwinkel_deg);
/*
*
 * @brief Calculates the difference in position (delta steps) and direction between current and target position.
 *
 * The function computes the shortest path (up to ±50 steps) and wraps around a 200-step cycle
 * to ensure minimal movement, depending on direction.
 *
 * @param current_pos   Current motor position (step index).
 * @param target_pos    Target motor position (step index).
 * @param delta_steps   Pointer to store the calculated number of steps to move.
 * @param direction     Pointer to store the calculated direction (MOTOR_FORWARD or MOTOR_BACKWARD).

void CalculateDeltaPosition(int32_t current_pos, int32_t target_pos, uint32_t *delta_steps, int8_t *direction);
*
 * @brief Calculates a step vector for segmented motor movement to ensure smoother acceleration or control.
 *
 * The function divides the total number of steps (`delta_steps`) into equal segments defined by `divider`.
 * The first step in the vector absorbs the remainder to account for rounding errors.
 * This is useful for microstepping, controlled acceleration, or shaped motion profiles.
 *
 * @param delta_steps   Total number of steps to divide.
 * @param step_vector   Array to be filled with step sizes.
 * @param step_count    Pointer to store the number of vector entries (segments).

void CalculateStepVector(uint32_t delta_steps, uint32_t *step_vector, uint32_t *step_count);

*/

#endif /* INC_MOTOR_ANGLE_H_ */
