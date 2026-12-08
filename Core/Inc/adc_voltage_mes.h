/*
 * adc_voltage_mes.h
 *
 *  Created on: Jan 12, 2025
 *      Author: THEBE
 */

#ifndef INC_ADC_VOLTAGE_MES_H_
#define INC_ADC_VOLTAGE_MES_H_

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#include "main.h"
#include "stm32wbxx_hal_adc.h"

#define C_SPEICHER_F 0.25  // Kapazität in Farad




/**
 * @brief Converts a raw ADC value to a corresponding voltage in millivolts.
 *
 * This function takes a digital ADC result and converts it into a voltage based on
 * the reference voltage and ADC resolution. The calculation typically assumes a
 * 12-bit ADC (0–4095) and a reference voltage of 3.3V unless otherwise specified.
 *
 * Formula used:
 *   Voltage (mV) = (adcValue / ADC_MAX_VALUE) * V_REF * 1000
 *
 * @param adcValue Raw ADC value (e.g., between 0 and 4095 for 12-bit ADC).
 * @return Corresponding voltage in millivolts as a float.
 */
float Convert_ADC_To_Voltage(uint32_t adcValue);
/**
 * @brief Performs a complete ADC measurement including calibration, start,
 *        conversion, and result-to-voltage conversion.
 *
 * This function handles the entire process of acquiring an analog signal via
 * the ADC. It includes optional calibration, starts the ADC, waits for conversion
 * to complete, and converts the raw ADC value into a voltage.
 *
 * @param hadc Pointer to the ADC handle structure.
 * @return The measured voltage in millivolts as a float.
 */
float Read_ADC_and_Calculate_Voltage(ADC_HandleTypeDef *hadc);
/**
 * @brief Calculates energy based on the given voltage value.
 *
 * This function computes the electrical energy using the provided voltage.
 * The specific formula depends on the context (E = 1/2 c*u^2).
 *
 * @param spannung Voltage value in volts.
 * @return Calculated energy as a float (unit depends on implementation context).
 */
float Berechne_Energie(float spannung);
#endif /* INC_ADC_VOLTAGE_MES_H_ */
