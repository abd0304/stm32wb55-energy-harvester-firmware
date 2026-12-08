/*
 * motor_angle.c
 *
 *  Created on: May 5, 2025
 *      Author: THEBE
 */
#include "motor_angle.h"
#include <math.h>
#include "motor_control.h"

// alpha 0° = 32.2 HZ , alpha 45° = 33.43 Hz , alpha 90° = 36.4 Hz

extern uint32_t first_start;
extern volatile uint32_t step_count;
extern volatile uint32_t target_steps;

void CalculateAlpha(float *alpha, float measured_freq) {
	float ratio = (REFERENCEFREQHZ - measured_freq) / FREQRANGE;

	if (ratio < -1.0f || ratio > 1.0f) {
		*alpha = 0.0f;
	} else {
		float result = acosf(ratio);
		result *= 180.0f / M_PI;
		*alpha = result;
	}
}


void Motor_MoveToAngle(float zielwinkel_deg)
{


	float aktueller_winkel_deg = current_pos * GRAD_PRO_STEP;
	float winkel_diff = zielwinkel_deg - aktueller_winkel_deg;
   // Kürzeste Drehrichtung wählen (auf [-180°, +180°] normalisieren)
    while (winkel_diff > 180.0f)  winkel_diff -= 360.0f;
    while (winkel_diff < -180.0f) winkel_diff += 360.0f;


	uint8_t  direction = (winkel_diff >= 0) ? MOTOR_FORWARD : MOTOR_BACKWARD;
	uint32_t steps = (uint32_t)(fabs(winkel_diff) / GRAD_PRO_STEP + 0.5f);

	current_pos = (int32_t)(zielwinkel_deg / GRAD_PRO_STEP + 0.5f);


	if (steps == 0) {

		return;
	}

	Motor_Start();
	HAL_Delay(2);

	if (HAL_GPIO_ReadPin(EN_GPIO_Port, EN_Pin) == GPIO_PIN_SET) {
		printf("❌ FAULT erkannt! Reset-Versuch...\n");

		// Reset-Puls auf EN
		HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_SET); // Deaktivieren
		HAL_Delay(2);
		HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET); // Neu aktivieren
		HAL_Delay(2);

		// Nochmal prüfen
		if (HAL_GPIO_ReadPin(EN_GPIO_Port, EN_Pin) == GPIO_PIN_SET) {
			printf("⚠️ FAULT bleibt bestehen. Bewegung abgebrochen.\n");
			return;
		} else {
			printf("✅ FAULT erfolgreich zurückgesetzt.\n");
		}
	}

	Motor_MoveSteps(steps, direction, 1000);

	while (step_count < target_steps) {
		__WFI();
	}

	Motor_Stop();

	current_pos = (int32_t)(zielwinkel_deg / GRAD_PRO_STEP + 0.5f);
}

