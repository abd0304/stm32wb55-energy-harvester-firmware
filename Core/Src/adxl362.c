// Function Implementations
#include"adxl362.h"

ADXL362_StatusTypeDef ADXL362_WriteRegister( ADXL362_HandleTypeDef *handle, uint8_t reg, uint8_t value) {
	uint8_t txBuffer[3] = {ADXL362_CMD_WRITE, reg, value};
	ADXL362_CS_LOW(handle);
	if (HAL_SPI_Transmit(handle->hspi, txBuffer, 3, HAL_MAX_DELAY) != HAL_OK) {
		ADXL362_CS_HIGH(handle);
		return ADXL362_ERROR;
	}
	ADXL362_CS_HIGH(handle);
	return ADXL362_OK;
}

ADXL362_StatusTypeDef ADXL362_ReadRegister( ADXL362_HandleTypeDef *handle, uint8_t reg, uint8_t *rxData) {
	uint8_t txBuffer[2] = {ADXL362_CMD_READ, reg};
	uint8_t rxBuffer[1] = {0};
	ADXL362_CS_LOW(handle);
	if (HAL_SPI_Transmit(handle->hspi, txBuffer, 2, HAL_MAX_DELAY) != HAL_OK) {
		ADXL362_CS_HIGH(handle);
		return ADXL362_ERROR;
	}
	if (HAL_SPI_Receive(handle->hspi, rxBuffer, 1, HAL_MAX_DELAY) != HAL_OK) {
		ADXL362_CS_HIGH(handle);
		return ADXL362_ERROR;
	}
	ADXL362_CS_HIGH(handle);
	*rxData = rxBuffer[0];
	return ADXL362_OK;
}
ADXL362_StatusTypeDef ADXL362_Init(ADXL362_HandleTypeDef *handle) {

	// Soft Reset
	if (ADXL362_WriteRegister(handle, ADXL362_REG_SOFT_RESET, ADXL362_SOFT_RESET_KEY) != ADXL362_OK) {
		return ADXL362_ERROR;
	}
	HAL_Delay(10); // Wait for reset to complete

	// Verify Device ID
	uint8_t deviceID = 0;
	if (ADXL362_ReadRegister(handle, ADXL362_REG_DEVID_AD, &deviceID) != ADXL362_OK || deviceID != 0xAD) {
		return ADXL362_ERROR;
	}

	// FIFO-Modus auf Stream setzen
	if( ADXL362_WriteRegister(handle, ADXL362_REG_FIFO_CONTROL, ADXL362_FIFO_MODE_STREAM)!= ADXL362_OK){
		return ADXL362_ERROR;
	}

	// Set FIFO Samples
	if (ADXL362_WriteRegister(handle, ADXL362_REG_FIFO_SAMPLES, ADXL362_FIFO_MAX_SAMPLES) != ADXL362_OK) {
		return ADXL362_ERROR;
	}

	// set measuring range  ±4g
	if (ADXL362_WriteRegister(handle, ADXL362_REG_FILTER_CTL, 0x13) != ADXL362_OK) {
		return ADXL362_ERROR;
	}


	return ADXL362_OK;
}
ADXL362_StatusTypeDef ADXL362_StartMeasurement(ADXL362_HandleTypeDef *handle) {
	// Write to POWER_CTL register to start measurement
	return ADXL362_WriteRegister(handle, ADXL362_REG_POWER_CTL, ADXL362_POWER_CTL_MEASURE);
}
ADXL362_StatusTypeDef ADXL362_ReadFIFO( ADXL362_HandleTypeDef *handle, int16_t *zData, uint16_t *numSamples) {

	uint8_t fifoEntriesL = 0, fifoEntriesH = 0;
	if (ADXL362_ReadRegister(handle, FIFO_ENTRIES_L, &fifoEntriesL) != ADXL362_OK ||
			ADXL362_ReadRegister(handle, FIFO_ENTRIES_H, &fifoEntriesH) != ADXL362_OK) {
		return ADXL362_ERROR;
	}
	uint16_t availableSamples = ((fifoEntriesH & 0x03) << 8) | fifoEntriesL;
	availableSamples -= (availableSamples % 3);

	if (availableSamples == 0) {
		*numSamples = 0;
		return ADXL362_OK;
	}

	if (availableSamples > ADXL362_FIFO_READ_SIZE) {
		availableSamples = ADXL362_FIFO_READ_SIZE;
	}

	uint8_t fifoBuffer[ADXL362_FIFO_READ_SIZE * 2] = {0};
	uint8_t fifoReadCommand = ADXL362_REG_FIFO_READ;

	ADXL362_CS_LOW(handle);
	if (HAL_SPI_Transmit(handle->hspi, &fifoReadCommand, 1, HAL_MAX_DELAY) != HAL_OK ||
			HAL_SPI_Receive(handle->hspi, fifoBuffer, availableSamples * 2, HAL_MAX_DELAY) != HAL_OK) {
		ADXL362_CS_HIGH(handle);
		return ADXL362_ERROR;
	}
	ADXL362_CS_HIGH(handle);

	uint16_t zIndex = 0;
	for (uint16_t i = 0; i + 2 < availableSamples; i += 3) {
		uint16_t raw = (fifoBuffer[(i + 2) * 2 + 1] << 8) | fifoBuffer[(i + 2) * 2];
		zData[zIndex++] = ConvertToSigned14Bit(raw & 0x3FFF);
	}

	*numSamples = zIndex;
	return ADXL362_OK;
}
float ConvertToG(int16_t rawValue) {
	int16_t correctedValue = rawValue - ADXL362_OFFSET;
	return (float)correctedValue / ADXL362_LSB_PER_G;
}
int16_t ConvertToSigned14Bit(uint16_t value) {
	if (value & (1 << 13)) {  // Bit 13 = Vorzeichenbit bei 14 Bit
		return (int16_t)(value | 0xC000);  // Sign-Erweiterung für 14 Bit
	} else {
		return (int16_t)value;
	}
}
