/*
 * adxl362.h
 *
 *  Created on: Dec 15, 2024
 *      Author: Abdulrhman Al Masalma
 */

#ifndef INC_ADXL362_H_
#define INC_ADXL362_H_



#include <stdint.h>
#include "main.h"

// Status Codes
typedef enum {
    ADXL362_OK = 0,
    ADXL362_ERROR,
    ADXL362_TIMEOUT,
    ADXL362_INVALID_PARAM
} ADXL362_StatusTypeDef;

// Define ADXL362 register addresses as constants
#define ADXL362_REG_DEVID_AD            0x00
#define ADXL362_REG_SOFT_RESET          0x1F
#define ADXL362_REG_POWER_CTL           0x2D
#define ADXL362_REG_INTMAP1             0x2A
#define ADXL362_REG_FIFO_CONTROL        0x28
#define ADXL362_REG_FIFO_SAMPLES        0x29
#define ADXL362_REG_FILTER_CTL          0x2C
#define ADXL362_REG_STATUS              0x0B
#define ADXL362_REG_FIFO_READ           0x0D

// ADXL362 Control Values
#define ADXL362_CMD_WRITE               0x0A
#define ADXL362_CMD_READ                0x0B
#define ADXL362_SOFT_RESET_KEY          0x52
#define ADXL362_POWER_CTL_MEASURE       0x02
#define ADXL362_FIFO_MODE_STREAM        0x02
#define ADXL362_ODR_400_HZ              0x07
#define ADXL362_RANGE_4G                0x01  // Setzt den Messbereich auf ±4g
// FIFO Configuration
#define ADXL362_FIFO_MAX_SAMPLES     	85		//85
#define ADXL362_FIFO_READ_SIZE       	(ADXL362_FIFO_MAX_SAMPLES * 6) // 6 Bytes per sample
#define FIFO_WATERMARK 					0x04
#define FIFO_ENTRIES_L					0x0C
#define FIFO_ENTRIES_H					0x0D
// Definitions
#define SAMPLING_FREQUENCY				100    // Sampling frequency in Hz (400 Hz for ADXL362)
#define ADXL362_OFFSET     				984  // empirisch gemessener Ruhewert
#define ADXL362_LSB_PER_G  				256  // bei ±4g

// ADXL362 Handle Structure
typedef struct {
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *cs_port;
    uint16_t cs_pin;
} ADXL362_HandleTypeDef;

// Macros for Chip Select (CS) Control

#define ADXL362_CS_LOW(handle)  HAL_GPIO_WritePin((handle)->cs_port, (handle)->cs_pin, GPIO_PIN_RESET)
#define ADXL362_CS_HIGH(handle) HAL_GPIO_WritePin((handle)->cs_port, (handle)->cs_pin, GPIO_PIN_SET)

// Function Prototypes

/**
 * @brief Writes a value to a register of the ADXL362 via SPI.
 * @param handle Pointer to the ADXL362 device handle.
 * @param reg Register address to write to.
 * @param value Value to write.
 * @retval ADXL362_OK if successful, otherwise ADXL362_ERROR.
 */
ADXL362_StatusTypeDef ADXL362_Init(ADXL362_HandleTypeDef *handle);
/**
 * @brief Reads a single byte from a register of the ADXL362.
 * @param handle Pointer to the ADXL362 device handle.
 * @param reg Register address to read from.
 * @param rxData Pointer to store the received data byte.
 * @retval ADXL362_OK if successful, otherwise ADXL362_ERROR.
 */
ADXL362_StatusTypeDef ADXL362_WriteRegister( ADXL362_HandleTypeDef *handle, uint8_t reg, uint8_t value);
/**
 * @brief Sends the command to the ADXL362 to enter measurement mode.
 * @param handle Pointer to the ADXL362 device handle.
 * @retval ADXL362_OK if successful, otherwise ADXL362_ERROR.
 */
ADXL362_StatusTypeDef ADXL362_ReadRegister( ADXL362_HandleTypeDef *handle, uint8_t reg, uint8_t *rxData);
/**
 * @brief Initializes the ADXL362 sensor, including reset, ID check, and configuration.
 * @param handle Pointer to the ADXL362 device handle.
 * @retval ADXL362_OK if initialization is successful, otherwise ADXL362_ERROR.
 */
ADXL362_StatusTypeDef ADXL362_StartMeasurement(ADXL362_HandleTypeDef *handle);
/**
 * @brief Reads and parses Z-axis acceleration data from the ADXL362 FIFO.
 * @param handle Pointer to the ADXL362 device handle.
 * @param zData Pointer to buffer where Z-axis samples will be stored.
 * @param numSamples Pointer to store the number of valid Z-axis samples read.
 * @retval ADXL362_OK if successful, otherwise ADXL362_ERROR.
 */
ADXL362_StatusTypeDef ADXL362_ReadFIFO( ADXL362_HandleTypeDef *handle, int16_t *zData, uint16_t *numSamples);
/**
 * @brief Converts a 14-bit unsigned value to a signed 16-bit integer with sign extension.
 * @param value 14-bit raw value.
 * @return Signed 16-bit value.
 */
int16_t ConvertToSigned14Bit(uint16_t value);
/**
 * @brief Converts a raw 14-bit acceleration value to acceleration in g.
 * @param rawValue Raw signed 14-bit acceleration value.
 * @return Acceleration in g as a float.
 */
float ConvertToG(int16_t rawValue);


#endif /* INC_ADXL362_H_ */
