/*
 * fft_analysis_with_lut.h
 *
 *  Created on: Jan 12, 2025
 *      Author: THEBE
 */

#ifndef INC_FFT_ANALYSIS_WITH_LUT_H_
#define INC_FFT_ANALYSIS_WITH_LUT_H_



#include <stdint.h>
#include <math.h>
#include "main.h"
#include "arm_math.h"
#include "stm32wbxx_hal.h"
#include "stm32wbxx_hal_rcc.h"
#include <float.h>

#define OFFSET_FFT 0
#define LUT_SIZE   21
#define LUT_FA_SIZE 12
//#define DF		   1.5625f	//400Hz 	0.390625f 100Hz
#define KALIB  	   52.23f



// Lookup-Tabellen
static const float LUT[LUT_SIZE] = {100, 39, 19, 12.3333, 9, 7, 5.6667, 4.7143, 4, 3.4444, 3, 2.6364, 2.3333, 2.0769, 1.8571, 1.6667, 1.5, 1.3529, 1.2222, 1.1053, 1};
static const float LUT_X[LUT_SIZE] = {0, 0.025, 0.05, 0.075, 0.1, 0.125, 0.15, 0.175, 0.2, 0.225, 0.25, 0.275, 0.3, 0.325, 0.35, 0.375, 0.4, 0.425, 0.45, 0.475, 0.5};
static const float freq_table[LUT_FA_SIZE] = {31.35, 31.4, 31.55, 31.75, 32.05, 32.4,32.8, 33.1, 33.5, 33.8, 34.0, 34.1};
static const float angle_table[LUT_FA_SIZE] = {0.0, 16.3, 32.7, 49.09, 65.45, 81.818,98.1818, 114.545, 130.909, 147.273, 163.636, 180.0};

// Externe Funktionen
/**
 * @brief Berechnet den Betrag der FFT eines Signals.
 *
 * @param signal Eingangssignal im Zeitbereich (float-Array).
 * @param length Länge des Eingangssignals.
 * @param fft_abs Ausgabe: Betrag der FFT-Ergebnisse.
 */
void FFT_abs( float *signal, uint16_t length, float *fft_abs);

/**
 * @brief Findet die dominante Frequenz und Amplitude im FFT-Spektrum.
 *
 * @param fft_abs Betragsspektrum der FFT.
 * @param length Länge des Spektrums (muss mit FFT_abs übereinstimmen).
 * @param fa Ausgabe: Dominante Frequenz (Hz).
 * @param amp Ausgabe: Amplitude der dominanten Frequenz.
 */
void Find_fa( float *fft_abs, uint16_t length, float *fa, float *amp);
/**
 * @brief Calculates the frequency values corresponding to the minimum and maximum
 *        amplitudes in an FFT spectrum, including sub-bin interpolation for the peak.
 *
 * This function analyzes an array of FFT magnitudes (`fft_abs`) to determine the
 * frequencies (`fa_min`, `fa_max`) corresponding to the lowest and highest spectral
 * components (within a defined range). It performs:
 *
 * - A search for the global minimum and maximum amplitude values (ignoring low-index noise).
 * - A conversion from index to frequency using the known frequency resolution `df`.
 * - A parabolic interpolation around the maximum amplitude to refine the peak frequency estimate.
 *
 * The function ignores the DC component and the very low-frequency bins (up to index 10)
 * to reduce the influence of noise or irrelevant components.
 *
 * @param fft_abs  Pointer to the array containing the magnitude of the FFT spectrum.
 * @param length   Length of the FFT magnitude array.
 * @param fa_min   Pointer to a float where the frequency of the minimum amplitude will be stored (in Hz).
 * @param fa_max   Pointer to a float where the frequency of the maximum amplitude will be stored (in Hz, interpolated).
 */
void calculate_fa_min_max_with_interpolation(float *fft_abs, uint16_t length, float *fa_min, float *fa_max,float *freq,float *currentAngle);

void calculate_fa_with_interpolation(float *fa,float *freq,float *angle);
#endif /* INC_FFT_ANALYSIS_WITH_LUT_H_ */
