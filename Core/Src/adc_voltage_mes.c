#include "adc_voltage_mes.h"


float Convert_ADC_To_Voltage(uint32_t adcValue)
{
	float v_ref =3.3;
    const uint32_t ADC_RESOLUTION = 4096; // 12-Bit-Auflösung

    return (((float)adcValue * v_ref) / ADC_RESOLUTION)*1000; // in mV
}
float Read_ADC_and_Calculate_Voltage(ADC_HandleTypeDef *hadc){

    uint16_t adcval = 0;
    float v = 0.0;
    HAL_StatusTypeDef ref;

    // Starte die ADC-Kalibrierung
       ref = HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
       if (ref != HAL_OK) {
           Error_Handler();
       }

       // Starte den ADC
       ref = HAL_ADC_Start(&hadc1);
       if (ref != HAL_OK) {
           Error_Handler();
       }

       // Warte auf die Konvertierung
       ref = HAL_ADC_PollForConversion(&hadc1, 20);
       if (ref != HAL_OK) {
           Error_Handler();
       }

       // Lese den ADC-Wert
       adcval = (uint16_t)HAL_ADC_GetValue(&hadc1);
       v = Convert_ADC_To_Voltage(adcval);
       return v;
}
float Berechne_Energie(float spannung)
{
    return 0.5 * C_SPEICHER_F * pow(spannung, 2);
}

