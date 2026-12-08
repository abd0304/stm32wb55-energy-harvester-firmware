#include "fft_analysis_with_lut.h"




void FFT_abs(float *signal, uint16_t length, float *fft_abs) {
    float fft_cmplx[length];
    float local_signal[length];

    memcpy(local_signal  , signal  , sizeof(float) * (length));

    length = length ;


    arm_rfft_fast_instance_f32 RFFT_F32_struct;

    // Initialisiere RFFT (voll!)
    arm_rfft_fast_init_f32(&RFFT_F32_struct, length);

    // Berechne FFT
    arm_rfft_fast_f32(&RFFT_F32_struct, local_signal, fft_cmplx, 0);

    // Berechne Betrag (nur bis Hälfte)
    arm_cmplx_mag_f32(fft_cmplx, fft_abs, length / 2);

}

void Find_fa( float *fft_abs, uint16_t length, float *fa, float *amp) {
	float fft_abs_copy[length];
	memcpy(fft_abs_copy, fft_abs, sizeof(float) * length);

for(int i= 0;i < 10;i++){
	fft_abs_copy[i]= 0.0f;
	fft_abs_copy[511 + i]= 0.0f;
}

	float val_max = 0, div = 0;
    uint32_t pos_max = 0, pos_LUT = 0;
    float is_left = 0;
    float df	  = 100.0f/length;
    uint16_t size_fft_abs = length - OFFSET_FFT;

    // Daten nach Offset durchsuchen
    const float *offset_pointer = fft_abs_copy + OFFSET_FFT;


    // Maximum im relevanten Bereich finden
    arm_max_f32(offset_pointer, size_fft_abs/2, &val_max, &pos_max);
     pos_max += OFFSET_FFT;

    // Verhältnis zwischen Maximum und benachbarten Werten berechnen
    if (fft_abs_copy[pos_max - 1] > fft_abs_copy[pos_max + 1]) {
        is_left = 1;
        div = fft_abs_copy[pos_max] / fft_abs_copy[pos_max - 1];
    } else {
        is_left = -1;
        div = fft_abs_copy[pos_max] / fft_abs_copy[pos_max + 1];
    }

    // Bestimme die Position im LUT basierend auf dem Verhältnis (div)
    float min_diff = FLT_MAX;
    for (uint16_t i = 0; i < LUT_SIZE; i++) {
        float diff = fabsf(LUT[i] - div);
        if (diff < min_diff) {
            min_diff = diff;
            pos_LUT = i;
        }
    }

    // Berechne Frequenz und Amplitude
    *fa = df * (pos_max - is_left * LUT_X[pos_LUT]) + 0.3f;
    *amp = (val_max / (length * KALIB)) * (M_PI * LUT_X[pos_LUT]) / arm_sin_f32(M_PI * LUT_X[pos_LUT]);		// 1024 durch lenght ersetzt
}



void calculate_fa_min_max_with_interpolation(float *fft_abs, uint16_t length, float *fa_min, float *fa_max,float *freq, float *currentAngle) {
	float fft_abs_copy[length];
	memcpy(fft_abs_copy, fft_abs, sizeof(float) * length);

	float min_amp = fft_abs_copy[12];
    float max_amp = fft_abs_copy[100];
    float temp    = 0;
    float df	  = 100.0f/length;
    uint32_t min_index = 0, max_index = 0;

    // Durchlaufe das FFT-Spektrum (ignoriere DC-Komponente bis Index 3)
    for (uint16_t i = 10; i < length / 2 - 1; i++) {
        if (fft_abs_copy[i] < min_amp ) {

            min_amp = fft_abs_copy[i];
            min_index = i;
        }
        if (fft_abs_copy[i] > max_amp) {

        	max_amp = fft_abs_copy[i];
            max_index = i;
        }
    }

    // Berechne Frequenzen für minimale und maximale Amplituden
    *fa_min = min_index * df;
    *fa_max = max_index * df;

    if(fa_min > fa_max){
    	 temp =*fa_min;
    	*fa_min = *fa_max;
    	*fa_max = temp;
    }

    // Parabelinterpolation zur genaueren Bestimmung der Frequenz
    if (max_index > 0 && max_index < length / 2 - 1) {
        float f_left = fft_abs_copy[max_index - 1];
        float f_right = fft_abs_copy[max_index + 1];
        float f_max = fft_abs_copy[max_index];

        // Parabelinterpolation
        float fa_interpolated = max_index - 0.5f * (f_left - f_right) / (f_left - 2 * f_max + f_right);
        *fa_max = fa_interpolated * df;
    }
    *currentAngle =360.0f;
    for (uint16_t i = 0; i < LUT_FA_SIZE; i++){
    	if((*fa_max - freq_table[i])<0.001f){
    		*freq = freq_table[i];
    		*currentAngle = angle_table[i];
    		break;
    	}
    }
}
void calculate_fa_with_interpolation(float *fa,float *freq,float *angle){

	int index =0;
	float p_1 =0;
	float p_2 =0;

    for (uint16_t i = 0; i < LUT_FA_SIZE; i++){
    	if((*fa - freq_table[i])<0.001f){
    		index++;
    	}
}
    p_1 =(*fa-freq_table[index])/(freq_table[index+1]-freq_table[index]);
    p_2 = p_1 *(angle_table[index+1]-angle_table[index]);
    *angle = angle_table[index] + p_2;
}
